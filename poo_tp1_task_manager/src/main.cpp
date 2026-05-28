#include "member.hpp"
#include "project.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

int main() {
    try {
        std::cout << "===== Inicio da demonstracao =====\n";

        // Agregados: existem fora do projeto e podem sobreviver a ele.
        auto ana = std::make_shared<Member>(1, "Ana");
        auto bruno = std::make_shared<Member>(2, "Bruno");

        std::cout << "Nome valido de Ana? " << (ana->has_valid_name() ? "sim" : "nao") << '\n';

        {
            // Dono da composicao: Project cria e controla o ciclo de vida das Tasks.
            Project project(101, "Sistema academico");
            project.add_member(ana);
            project.add_member(bruno);

            project.add_task(1, "Modelar classes", 4);
            project.add_task(2, "Implementar build CMake", 2);

            Task& modeling_task = project.get_task(0);
            modeling_task.add_checklist_item("Criar atributos privados");
            modeling_task.add_checklist_item("Criar getters const");
            modeling_task.finish_checklist_item(0);
            modeling_task.finish_checklist_item(1);
            modeling_task.finish();
            ana->register_completed_task();

            Task& build_task = project.get_task(1);
            build_task.add_checklist_item("Escrever CMakeLists.txt");
            build_task.finish_checklist_item(0);
            build_task.finish();
            bruno->register_completed_task();

            std::cout << "\n===== Relatorio dentro do bloco =====\n";
            std::cout << project.format_report();

            std::cout << "===== Saindo do bloco do projeto =====\n";
        }

        std::cout << "===== Fora do bloco do projeto =====\n";
        std::cout << "Agregado ainda existe: " << ana->format_summary() << '\n';
        std::cout << "Agregado ainda existe: " << bruno->format_summary() << '\n';

        std::cout << "===== Fim da demonstracao =====\n";
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
