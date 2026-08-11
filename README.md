# Gerenciador de Tarefas - POO 2026.1 - TP1, TP2 e TP3

Projeto em C++20 para gerenciamento de projetos, membros, tarefas e checklists. O TP3 acrescenta programação genérica, tratamento de erros, STL, concorrência, serialização JSON, SOLID, testes Catch2 e interface Qt Widgets.

## Estrutura

```text
poo_tp1_task_manager/
|-- CMakeLists.txt
|-- src/
|   |-- task.hpp/.cpp
|   |-- development_task.hpp/.cpp
|   |-- meeting_task.hpp/.cpp
|   |-- project.hpp/.cpp
|   |-- member.hpp/.cpp
|   |-- checklist_item.hpp/.cpp
|   |-- entity_registry.hpp
|   |-- counted.hpp
|   |-- domain_error.hpp
|   |-- state.hpp
|   |-- serialization.hpp/.cpp
|   |-- repository.hpp
|   |-- json_repository.hpp/.cpp
|   |-- memory_repository.hpp/.cpp
|   |-- concurrent_task_processor.hpp/.cpp
|   |-- app.hpp/.cpp
|   |-- main.cpp
|   |-- gui_main.cpp
|   `-- main_window.hpp/.cpp
`-- tests/
    |-- test_tp2.cpp
    |-- test_tp3.cpp
    `-- concept_violation.cpp
```

As classes, funções e variáveis usam identificadores em inglês e `snake_case`. Os comentários do código são escritos em português.

## Build C++20

Execute a partir de `poo_tp1_task_manager`:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/task_manager
```

O CMake fixa C++20 e ativa `-Wall -Wextra -pedantic`. As dependências são obtidas por `FetchContent`:

- nlohmann/json v3.12.0;
- Catch2 v3.5.2.

## Programação Genérica

### Template e concept

`entity_registry<T>` representa um registro tipado de referências não proprietárias. Ele fornece inserção, acesso indexado e busca por ID. O concept `identifiable` exige que `T` forneça `get_id() const` convertível para `int`.

O `main()` instancia o mesmo template com dois tipos distintos:

```cpp
entity_registry<member> member_registry;
entity_registry<task> task_registry;
```

### CRTP

`counted<derived>` adiciona contagem estática de instâncias a `development_task` e `meeting_task`. CRTP foi escolhido neste ponto porque o comportamento é resolvido em compilação, cada tipo concreto mantém sua própria contagem e nenhuma nova chamada virtual é necessária. A hierarquia `task` continua virtual para o polimorfismo de domínio introduzido no TP2.

### Ranges

O pipeline seleciona tarefas abertas, transforma cada tarefa em título e limita a saída:

```cpp
auto open_task_titles = model.get_tasks()
    | views::filter([](const auto& item) {
          return item != nullptr && !item->get_finished();
      })
    | views::transform([](const auto& item) {
          return item->get_title();
      })
    | views::take(3);
```

Antes, essa operação exigia um laço com condição, extração do título, contador e interrupção manual. O pipeline registra essas três transformações diretamente na composição das views.

### Violação intencional do concept

O arquivo `tests/concept_violation.cpp` tenta instanciar `entity_registry<int>`. Ele não participa do build normal.

```bash
cmake --build build --target concept_violation
```

Resultado esperado: falha de compilação citando `identifiable`, `constraints not satisfied` e a expressão ausente `value.get_id()`.

## Tratamento de erros

A hierarquia própria contém:

- `domain_error`: base derivada de `std::runtime_error`;
- `invalid_task_error`;
- `invalid_member_error`;
- `task_not_found_error`;
- `persistence_error`.

`project::find_task_by_id()` retorna `std::optional<std::reference_wrapper<const task>>`. Ausência produz `std::nullopt`. Operações que exigem a existência da tarefa, como remoção, lançam `task_not_found_error`.

`load_result` é `std::variant<project_state, std::string>`. O programa demonstra o tratamento das duas alternativas com `std::visit`.

## STL e concorrência

### Contêineres

- `std::vector<std::unique_ptr<task>>`: mantém propriedade exclusiva e ordem de apresentação das tarefas;
- `std::map<int, std::shared_ptr<member>>`: associa cada membro ao seu ID e impede IDs duplicados no projeto.

### Algoritmos

- `std::accumulate`: soma de horas e progresso;
- `std::max_element`: maior prioridade;
- `std::count_if`: contagem acima de um limite capturado;
- `std::transform`: criação de uma visão não proprietária;
- `std::sort`: relatório ordenado por prioridade.

### Concorrência

`calculate_priorities_parallel()` executa o cálculo independente de cada tarefa com `std::async(std::launch::async, ...)`. As escritas no mapa compartilhado são protegidas por `std::mutex` e `std::lock_guard`. Cada `future` é coletado com `get()`. Os testes comparam o mapa paralelo ao resultado serial.

## Serialização JSON

Os `to_json/from_json` não intrusivos ficam em `serialization.cpp`. O documento contém:

- `version` na raiz, atualmente `1`;
- `type` em cada tarefa polimórfica;
- estado do projeto, membros, tarefas e checklists;
- campos específicos de desenvolvimento e reunião.

`json_repository` grava e lê `estado.json`. Versões e tipos desconhecidos produzem erro explícito. O teste de round-trip compara o estado restaurado ao original campo a campo.

## SOLID

- **SRP:** domínio, serialização, persistência, concorrência e GUI ficam em componentes separados. A extração de `serialization.cpp` e dos repositórios é a refatoração SRP principal.
- **OCP:** novos mecanismos de persistência podem implementar `repository` sem alterar `app`. A interface `repository` é o ponto de extensão destacado.
- **LSP:** `development_task` e `meeting_task` podem ser usadas por `task&` ou `task*`, mantendo cálculo, resumo e estado esperados pela base.
- **ISP:** `reportable` oferece apenas geração de relatório e `repository` oferece apenas persistência do estado.
- **DIP:** `app` recebe `repository&` no construtor e não depende de arquivo, JSON ou Qt.

As implementações são:

- `json_repository`: produção, com arquivo JSON;
- `memory_repository`: testes, sem arquivo ou rede.

## Testes Catch2

`tests/test_tp3.cpp` cobre template/concept, CRTP, exceções, optional, variant, JSON, DIP, algoritmos e concorrência. `tests/test_tp2.cpp` preserva os testes de destruição virtual, polimorfismo e interface.

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

Validação local em 11/08/2026: 10 `TEST_CASE`s e 46 asserções aprovadas. No Windows, um teste CTest executa a suíte completa. Em outras plataformas, `catch_discover_tests` registra cada caso individualmente.

## Sanitizers

Use builds separados em uma plataforma GCC/Clang que forneça os runtimes correspondentes.

AddressSanitizer e UndefinedBehaviorSanitizer:

```bash
cmake -S . -B build_asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON
cmake --build build_asan
ctest --test-dir build_asan --output-on-failure
./build_asan/task_manager
```

ThreadSanitizer:

```bash
cmake -S . -B build_tsan -DCMAKE_BUILD_TYPE=Debug -DENABLE_TSAN=ON
cmake --build build_tsan
ctest --test-dir build_tsan --output-on-failure
./build_tsan/task_manager
```

O ambiente MinGW usado no desenvolvimento não contém `libasan`, `libubsan` ou `libtsan`. O workflow Linux em `.github/workflows/ci.yml` executa os builds separados.

## Qt Widgets

A interface é uma camada fina sobre `app`. Ela lista tarefas e permite adicionar, remover, calcular prioridades, salvar e carregar. Regras de validação, processamento e persistência permanecem no núcleo.

Build com Qt6:

```bash
cmake -S . -B build_gui -DCMAKE_BUILD_TYPE=Debug -DBUILD_GUI=ON
cmake --build build_gui --target gui
./build_gui/gui
```

No MSYS2 MinGW64, a dependência pode ser instalada com:

```bash
pacman -S mingw-w64-x86_64-qt6-base
```

![Interface Qt do gerenciador](docs/images/qt_gui.png)

## Evidências verificadas

- compilação C++20 sem warnings no GCC 16.1.0;
- executável principal concluído com código zero;
- JSON gerado com `version: 1` e tipos `development`/`meeting`;
- round-trip igual campo a campo;
- resultado paralelo igual ao serial;
- 10 casos Catch2 aprovados;
- falha do concept cita a restrição `identifiable`;
- Qt6 Widgets compilado e janela executada.
