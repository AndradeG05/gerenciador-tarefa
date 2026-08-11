#include "app.hpp"
#include "concurrent_task_processor.hpp"
#include "development_task.hpp"
#include "domain_error.hpp"
#include "entity_registry.hpp"
#include "json_repository.hpp"
#include "meeting_task.hpp"
#include "memory_repository.hpp"
#include "member.hpp"
#include "project.hpp"
#include "reportable.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>

namespace {

void print_report(const reportable& value) {
    std::cout << value.format_report();
}

void print_load_result(const load_result& result) {
    std::visit(
        [](const auto& value) {
            using value_type = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<value_type, project_state>) {
                std::cout << "Estado carregado: " << value.name
                          << " | tarefas: " << value.tasks.size() << '\n';
            } else {
                std::cout << "Mensagem de carregamento: " << value << '\n';
            }
        },
        result);
}

project make_sample_project() {
    auto ana = std::make_shared<member>(1, "Ana");
    auto bruno = std::make_shared<member>(2, "Bruno");

    project model{101, "Sistema academico"};
    model.add_member(ana);
    model.add_member(bruno);
    model.add_task(std::make_unique<development_task>(
        10, "Implementar recursos do TP3", 6, 4, "C++"));
    model.add_task(std::make_unique<meeting_task>(
        11, "Revisar entrega", 1, 5, 60));

    task& implementation = model.get_task(0);
    implementation.add_checklist_item("Implementar dominio");
    implementation.add_checklist_item("Executar testes");
    implementation.finish_checklist_item(0);
    implementation.finish_checklist_item(1);
    implementation.finish();
    ana->register_completed_task();

    task& review = model.get_task(1);
    review.add_checklist_item("Conferir README");
    return model;
}

}

int main() {
    try {
        std::cout << "===== TP3 - demonstracao completa =====\n";
        project model = make_sample_project();

        std::cout << "\n===== Relatorio do dominio =====\n";
        print_report(model);

        std::cout << "\n===== Q1: template, concept e CRTP =====\n";
        entity_registry<member> member_registry;
        for (const auto& entry : model.get_members()) {
            member_registry.add(*entry.second);
        }
        entity_registry<task> task_registry;
        for (const auto& item : model.get_tasks()) {
            task_registry.add(*item);
        }
        std::cout << "Registros de member: " << member_registry.size() << '\n';
        std::cout << "Registros de task: " << task_registry.size() << '\n';
        std::cout << "Busca do member 1: "
                  << member_registry.find(1)->get().get_name() << '\n';
        std::cout << "development_task vivas: " << development_task::alive() << '\n';
        std::cout << "meeting_task vivas: " << meeting_task::alive() << '\n';

        namespace views = std::ranges::views;
        auto open_task_titles = model.get_tasks()
            | views::filter([](const auto& item) {
                  return item != nullptr && !item->get_finished();
              })
            | views::transform([](const auto& item) {
                  return item->get_title();
              })
            | views::take(3);
        std::cout << "Tarefas abertas pelo pipeline de ranges:\n";
        for (const auto& title : open_task_titles) {
            std::cout << "  - " << title << '\n';
        }

        std::cout << "\n===== Q2: excecoes, optional e variant =====\n";
        try {
            development_task invalid{99, "", 2, 3, "C++"};
            static_cast<void>(invalid);
        } catch (const domain_error& error) {
            std::cout << "Excecao capturada pela base: " << error.what() << '\n';
        }

        const auto found = model.find_task_by_id(10);
        const auto missing = model.find_task_by_id(999);
        std::cout << "optional encontrado: "
                  << (found.has_value() ? found->get().get_title() : "nao encontrado")
                  << '\n';
        std::cout << "optional ausente: "
                  << (missing.has_value() ? "encontrado" : "std::nullopt") << '\n';

        memory_repository memory;
        print_load_result(memory.load());
        memory.save(model.to_state());
        print_load_result(memory.load());

        std::cout << "\n===== Q3: STL e concorrencia =====\n";
        std::cout << "Horas totais com accumulate: "
                  << model.calculate_total_hours() << '\n';
        std::cout << "Tarefas com prioridade acima de 10: "
                  << model.count_high_priority_tasks(10.0) << '\n';
        std::cout << "Ordem por prioridade com sort:\n";
        for (const task* item : model.tasks_sorted_by_priority()) {
            std::cout << "  - " << item->get_title()
                      << ": " << item->calculate_priority() << '\n';
        }

        const priority_result serial =
            calculate_priorities_serial(model.get_tasks());
        const priority_result parallel =
            calculate_priorities_parallel(model.get_tasks());
        std::cout << "Resultado paralelo igual ao serial: "
                  << (parallel == serial ? "sim" : "nao") << '\n';

        std::cout << "\n===== Q4: JSON e DIP =====\n";
        const project_state original = model.to_state();
        json_repository disk{"estado.json"};
        app core{std::move(model), disk};
        core.save();
        const load_result disk_result = core.load();
        print_load_result(disk_result);
        std::cout << "Round-trip campo a campo: "
                  << (core.model().to_state() == original ? "igual" : "diferente")
                  << '\n';

        memory_repository test_repository;
        app test_core{project::from_state(original), test_repository};
        test_core.save();
        print_load_result(test_core.load());
        std::cout << "DIP em memoria: nenhum arquivo adicional necessario\n";

        std::cout << "\n===== Fim da demonstracao =====\n";
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
