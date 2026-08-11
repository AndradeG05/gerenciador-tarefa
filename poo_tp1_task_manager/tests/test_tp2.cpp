#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "development_task.hpp"
#include "meeting_task.hpp"
#include "project.hpp"
#include "reportable.hpp"
#include "task_utils.hpp"

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

class cout_capture {
private:
    std::ostringstream buffer_;
    std::streambuf* previous_;

public:
    cout_capture() : previous_(std::cout.rdbuf(buffer_.rdbuf())) {}

    ~cout_capture() {
        std::cout.rdbuf(previous_);
    }

    std::string str() const {
        return buffer_.str();
    }
};

std::string report_via_interface(const reportable& value) {
    return value.format_report();
}

}

TEST_CASE("Q1: cadeia de destruicao derivada -> base via ponteiro base") {
    cout_capture capture;

    task* item = new meeting_task(1, "Alinhamento", 1, 3, 30);
    delete item;

    const std::string output = capture.str();
    const std::string::size_type derived_pos = output.find("~meeting_task");
    const std::string::size_type base_pos = output.find("~task");

    REQUIRE(derived_pos != std::string::npos);
    REQUIRE(base_pos != std::string::npos);
    REQUIRE(derived_pos < base_pos);
}

TEST_CASE("Q2: polimorfismo dinamico via vector de unique_ptr") {
    cout_capture capture;

    std::vector<std::unique_ptr<task>> tasks;
    tasks.push_back(std::make_unique<development_task>(1, "Implementar polimorfismo", 6, 4, "C++"));
    tasks.push_back(std::make_unique<meeting_task>(2, "Planejamento da sprint", 1, 5, 60));

    REQUIRE(tasks.at(0)->calculate_priority() == Catch::Approx(24.0));
    REQUIRE(tasks.at(1)->calculate_priority() == Catch::Approx(10.0));

    REQUIRE(tasks.at(0)->format_summary().find("tipo: desenvolvimento") != std::string::npos);
    REQUIRE(tasks.at(1)->format_summary().find("tipo: desenvolvimento") == std::string::npos);

    const task* highest = find_highest_priority(tasks);
    REQUIRE(highest != nullptr);
    REQUIRE(highest->get_id() == 1);
    REQUIRE(highest->calculate_priority() == Catch::Approx(24.0));

    tasks.clear();
    REQUIRE(tasks.empty());
    REQUIRE(find_highest_priority(tasks) == nullptr);
}

TEST_CASE("Q3: interface pura acessada por referencia sem conhecer o tipo concreto") {
    cout_capture capture;

    development_task item(3, "Documentar heranca avancada", 2, 1, "Markdown");
    const std::string task_report = report_via_interface(item);

    REQUIRE(task_report.find("Relatorio da tarefa de desenvolvimento") != std::string::npos);
    REQUIRE(task_report.find("Documentar heranca avancada") != std::string::npos);
    REQUIRE(task_report.find("Markdown") != std::string::npos);

    project model(500, "Projeto de testes");
    model.add_task(std::make_unique<development_task>(4, "Configurar Catch2", 3, 2, "CMake"));

    const std::string project_report = report_via_interface(model);

    REQUIRE(project_report.find("Projeto #500") != std::string::npos);
    REQUIRE(project_report.find("Configurar Catch2") != std::string::npos);
}
