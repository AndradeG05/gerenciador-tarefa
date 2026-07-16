# Gerenciador de Tarefas — POO 2026.1

Sistema de gerenciamento de projetos e tarefas em C++17, desenvolvido para a disciplina de Programação Orientada a Objetos (UFPB — Centro de Informática).

O gerenciador organiza **projetos** compostos por **tarefas** (de desenvolvimento e de reunião), com **checklists**, **membros de equipe**, cálculo de **prioridade** e emissão de **relatórios**. A primeira parte do trabalho estabeleceu o domínio com encapsulamento, composição e agregação via smart pointers; esta continuação evolui o sistema com herança, polimorfismo dinâmico, interface pura e testes automatizados.

## Estrutura do projeto

```
poo_tp1_task_manager/
├── CMakeLists.txt
├── run_output.txt
├── src/
│   ├── main.cpp
│   ├── member.hpp / member.cpp
│   ├── checklist_item.hpp / checklist_item.cpp
│   ├── task.hpp / task.cpp
│   ├── development_task.hpp / development_task.cpp
│   ├── meeting_task.hpp / meeting_task.cpp
│   ├── reportable.hpp
│   ├── task_utils.hpp / task_utils.cpp
│   └── project.hpp / project.cpp
└── tests/
    └── test_tp2.cpp
```

## Diagrama UML

```
                <<abstract>>                            <<interface>>
 +---------------------------------------+   +--------------------------------+
 |                 Task                  |   |           Reportable           |
 +---------------------------------------+   +--------------------------------+
 | - id_: int                            |   | + format_report(): string = 0  |
 | - title_: string                      |   | + ~Reportable() <<virtual>>    |
 | - estimated_hours_: int               |   +--------------------------------+
 | - finished_: bool                     |         △                  △
 | - checklist_items_:                   |         ┆                  ┆
 |     vector<unique_ptr<ChecklistItem>> |         ┆ (implementa)     ┆ (implementa)
 +---------------------------------------+         ┆                  ┆
 | + calculate_priority(): double = 0    |         ┆                  ┆
 | + format_summary(): string <<virtual>>|         ┆                  ┆
 | + ~Task() <<virtual>>                 |         ┆                  ┆
 +---------------------------------------+         ┆                  ┆
        △                       △                  ┆                  ┆
        |                       |                  ┆                  ┆
        | (herda)               | (herda)          ┆                  ┆
 +----------------------+  +-----------------------+--+   +-----------+-----------+
 | MeetingTask <<final>>|  |    DevelopmentTask       |   |        Project        |
 +----------------------+  +--------------------------+   +-----------------------+
 | - participants_: int |  | - complexity_: int       |   | - id_: int            |
 | - duration_minutes_: |  | - language_: string      |   | - name_: string       |
 |     int              |  +--------------------------+   | - tasks_: vector<     |
 +----------------------+  | + calculate_priority()   |   |     unique_ptr<Task>> |
 | + calculate_priority()|  | + format_summary()      |   | - members_: vector<   |
 +----------------------+  | + format_report()        |   |     shared_ptr<Member>>|
                           +--------------------------+   +-----------------------+
                                                          | + format_report()     |
                                                          +-----------------------+

 Relações de herança (▷ = triângulo vazio apontando para a base/interface):
   Task <<abstract>>        ◁—— DevelopmentTask
   Task <<abstract>>        ◁—— MeetingTask <<final>>
   Reportable <<interface>> ◁┄┄ DevelopmentTask   (herança múltipla: Task + Reportable)
   Reportable <<interface>> ◁┄┄ Project

 Relações da primeira parte (mantidas):
   Project ◆——— Task            (composição: Project é dono do ciclo de vida)
   Task    ◆——— ChecklistItem   (composição)
   Project ◇——— Member          (agregação: Member sobrevive ao Project)
```

## Hierarquia de herança

- **`Task`** é a base abstrata do domínio: define o método virtual puro `calculate_priority() const = 0`, o método virtual não-puro `format_summary() const` com implementação padrão, e destrutor virtual com rastreamento via `std::cout`.
- **`DevelopmentTask`** (tarefas de código, com linguagem e complexidade 1–5) e **`MeetingTask`** (reuniões, com participantes e duração) são as especializações concretas, cada uma com sua própria política de prioridade:
  - desenvolvimento: `horas estimadas × complexidade`
  - reunião: `participantes × (duração / 30 min)`
- `DevelopmentTask::format_summary()` estende o resumo padrão chamando `Task::format_summary()` e complementando com os dados de desenvolvimento; `MeetingTask` reutiliza a implementação padrão da base.
- O destrutor virtual é demonstrado no fluxo do programa: uma tarefa criada dinamicamente é mantida via `Task*` e destruída com `delete` — a saída registra `~MeetingTask` antes de `~Task`.

## Polimorfismo dinâmico

- O backlog geral do gerenciador é um `std::vector<std::unique_ptr<Task>>` preenchido com `std::make_unique` de todos os tipos de tarefa.
- A iteração com `const auto&` chama `format_summary()` e `calculate_priority()` via ponteiro para a base, e o despacho virtual executa a implementação correta de cada tipo.
- A função livre `find_highest_priority(const std::vector<std::unique_ptr<Task>>&)` percorre o backlog e retorna um ponteiro não-proprietário (`const Task*`) para a tarefa mais urgente; `Project::find_most_urgent_task()` reutiliza essa mesma função.
- A destruição correta é visível ao limpar o backlog com `clear()`: os destrutores executam na ordem derivada → base, sem vazamentos (verificável com AddressSanitizer no modo Debug).

## Interface Reportable

- **`Reportable`** é uma interface pura: sem atributos de dado, com o único método `format_report() const = 0` e destrutor virtual. Ela modela a capacidade "gerar relatório", independente da hierarquia de tarefas.
- **`DevelopmentTask`** usa herança múltipla pública: herda da base abstrata `Task` e da interface `Reportable` (sem diamante, pois a interface não tem estado). **`Project`** também implementa `Reportable`.
- No programa, a função `print_report(const Reportable&)` emite relatórios tanto de projetos quanto de tarefas por referência à interface, sem conhecer o tipo concreto.

## Herança Avançada

`MeetingTask` é marcada como **`final`** porque representa um conceito-folha do domínio: uma reunião já é o nível mais específico de tarefa de coordenação, e suas invariantes (participantes > 0, duração > 0, prioridade derivada de participantes × duração) foram validadas no construtor sob essa premissa. As garantias de design oferecidas são:

1. **Preservação de invariantes** — nenhuma subclasse pode contornar as validações nem redefinir `calculate_priority()` de forma inconsistente com o contrato da hierarquia.
2. **Segurança na evolução** — o compilador bloqueia qualquer tentativa de especialização (`error: cannot derive from 'final' base`), transformando uma decisão de design em regra verificada em tempo de compilação.
3. **Possibilidade de devirtualização** — como o tipo dinâmico de um `MeetingTask` é conhecido, o compilador pode substituir chamadas virtuais por chamadas diretas quando o tipo estático é `MeetingTask`.

## Testes automatizados (Catch2)

O Catch2 v3.5.2 é integrado via `FetchContent` no `CMakeLists.txt`. O arquivo `tests/test_tp2.cpp` contém 3 `TEST_CASE`s:

1. **Cadeia de destruição** — captura `std::cout` e verifica que `~MeetingTask` executa antes de `~Task` ao deletar via ponteiro base.
2. **Polimorfismo dinâmico** — cria tarefas via `unique_ptr<Task>`, confere as prioridades com `REQUIRE`/`Catch::Approx` e valida `find_highest_priority`.
3. **Interface por referência** — passa objetos por `const Reportable&` e verifica o conteúdo dos relatórios sem conhecer o tipo concreto.

## Como compilar e executar

```bash
cd poo_tp1_task_manager
cmake -B build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
./build/task_manager
```

No modo Debug, AddressSanitizer e UBSan são habilitados automaticamente para o executável principal (em MinGW/Windows, use `-DCMAKE_BUILD_TYPE=Release`, pois o MinGW não oferece o runtime dos sanitizers).

## Como rodar os testes

```bash
cd poo_tp1_task_manager
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cd build && ctest --output-on-failure
```

Saída esperada: `100% tests passed`.

A saída completa de uma execução do programa principal está registrada em `poo_tp1_task_manager/run_output.txt`.
