#include "development_task.hpp"
#include "meeting_task.hpp"
#include "member.hpp"
#include "project.hpp"
#include "reportable.hpp"
#include "task_utils.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <vector>

namespace {

void print_report(const Reportable& reportable) {
    std::cout << reportable.format_report();
}

}

int main() {
    try {
        std::cout << "===== Gerenciador de Tarefas =====\n";

        auto ana = std::make_shared<Member>(1, "Ana");
        auto bruno = std::make_shared<Member>(2, "Bruno");

        {
            Project project(101, "Sistema academico");
            project.add_member(ana);
            project.add_member(bruno);

            project.add_task(std::make_unique<DevelopmentTask>(1, "Modelar hierarquia de classes", 4, 3, "C++"));
            project.add_task(std::make_unique<MeetingTask>(2, "Planejamento da sprint", 1, 5, 60));

            Task& modeling_task = project.get_task(0);
            modeling_task.add_checklist_item("Criar base abstrata");
            modeling_task.add_checklist_item("Criar derivadas concretas");
            modeling_task.finish_checklist_item(0);
            modeling_task.finish_checklist_item(1);
            modeling_task.finish();
            ana->register_completed_task();

            Task& planning_task = project.get_task(1);
            planning_task.add_checklist_item("Definir pauta da sprint");
            planning_task.finish_checklist_item(0);
            planning_task.finish();
            bruno->register_completed_task();

            std::cout << "\n----- Relatorio do projeto -----\n";
            print_report(project);

            std::cout << "\n----- Encerrando o projeto -----\n";
        }

        std::cout << "\n----- Tarefa avulsa registrada e cancelada -----\n";
        Task* standalone_task = new MeetingTask(90, "Retrospectiva", 1, 4, 45);
        std::cout << standalone_task->format_summary() << '\n';
        delete standalone_task;

        std::cout << "\n----- Backlog geral de tarefas -----\n";
        std::vector<std::unique_ptr<Task>> backlog;
        backlog.push_back(std::make_unique<DevelopmentTask>(10, "Implementar polimorfismo", 6, 4, "C++"));
        backlog.push_back(std::make_unique<DevelopmentTask>(11, "Escrever testes Catch2", 3, 2, "C++"));
        backlog.push_back(std::make_unique<MeetingTask>(12, "Revisao de codigo", 2, 3, 30));

        for (const auto& task : backlog) {
            std::cout << task->format_summary() << '\n';
            std::cout << "  prioridade: " << task->calculate_priority() << '\n';
        }

        const Task* most_urgent = find_highest_priority(backlog);
        if (most_urgent != nullptr) {
            std::cout << "Tarefa mais urgente do backlog: " << most_urgent->get_title()
                      << " (" << most_urgent->calculate_priority() << ")\n";
        }

        std::cout << "\n----- Relatorio individual de tarefa -----\n";
        {
            DevelopmentTask documentation_task(20, "Documentar o gerenciador", 2, 1, "Markdown");
            print_report(documentation_task);
        }

        std::cout << "\n----- Limpando o backlog -----\n";
        backlog.clear();

        std::cout << "\n----- Resumo da equipe -----\n";
        std::cout << ana->format_summary() << '\n';
        std::cout << bruno->format_summary() << '\n';

        std::cout << "\n===== Encerrando o gerenciador =====\n";
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
