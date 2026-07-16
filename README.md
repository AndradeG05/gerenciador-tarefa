# Gerenciador de Tarefas
​
Trabalho da disciplina de POO (UFPB, 2026.1). É um gerenciador de tarefas em C++17.
projetos têm tarefas e membros de equipe, tarefas têm checklists e prioridade, e dá
pra gerar relatórios de tudo. A primeira parte montou a base do sistema (composição,
agregação e smart pointers). Nesta segunda parte o sistema ganhou herança,
polimorfismo, interface pura e testes automatizados.
​
## Como está organizado
​
```
poo_tp1_task_manager/
├── CMakeLists.txt
├── run_output.txt        (saída de uma execução)
├── src/                  (código do gerenciador)
└── tests/test_tp2.cpp    (testes com Catch2)
```
​
## O que foi feito
​
**Herança:** `Task` virou uma classe abstrata. Ela define `calculate_priority()`
(puro, cada tipo de tarefa calcula do seu jeito), `format_summary()` (virtual com
implementação padrão) e destrutor virtual. As derivadas são `DevelopmentTask`
(prioridade = horas × complexidade) e `MeetingTask` (prioridade = participantes ×
duração/30min). A `DevelopmentTask` sobrescreve `format_summary()` reaproveitando a
versão da base com `Task::format_summary()`; a `MeetingTask` usa a versão padrão mesmo.
​
**Polimorfismo:** o backlog é um `vector<unique_ptr<Task>>` preenchido com
`make_unique`. Percorrendo com `const auto&`, cada chamada de método executa a versão
certa da derivada. A função livre `find_highest_priority()` recebe o vetor e devolve
um ponteiro não-proprietário pra tarefa mais urgente. A destruição correta dá pra ver
no `clear()`: os destrutores rodam na ordem derivada → base.
​
**Interface:** `Reportable` é uma interface pura (sem atributos, só `format_report() = 0`
e destrutor virtual). `DevelopmentTask` herda de `Task` **e** de `Reportable` (herança
múltipla, sem diamante porque a interface não tem estado). `Project` também implementa.
No main tem uma função que recebe `const Reportable&` e imprime o relatório sem saber
o tipo concreto.
​
## Herança Avançada
​
Marquei `MeetingTask` como **`final`** porque reunião já é o tipo mais específico de
tarefa de coordenação do sistema — não faz sentido alguém especializar ela de novo.
Com o `final`, o compilador garante isso: ninguém consegue criar uma subclasse que
fure as validações do construtor ou troque a fórmula de prioridade. De bônus, o
compilador pode transformar chamadas virtuais em chamadas diretas quando sabe que o
objeto é um `MeetingTask` (devirtualização).
​
## Como compilar e rodar
​
```bash
cd poo_tp1_task_manager
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/task_manager
```
​
## Como rodar os testes
​
O Catch2 (v3.5.2) é baixado automaticamente pelo CMake na primeira configuração
(precisa de internet). São 3 casos de teste: cadeia de destruição, polimorfismo no
vetor e interface por referência.
​
```bash
cd build
ctest --output-on-failure
```
​
Saída esperada: `100% tests passed, 0 tests failed out of 3`
​
