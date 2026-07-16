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

class CoutCapture {
private:
    std::ostringstream buffer_;
    std::streambuf* previous_;

public:
    CoutCapture() : previous_(std::cout.rdbuf(buffer_.rdbuf())) {}

    ~CoutCapture() {
        std::cout.rdbuf(previous_);
    }

    std::string str() const {
        return buffer_.str();
    }
};

std::string report_via_interface(const Reportable& reportable) {
    return reportable.format_report();
}

}

TEST_CASE("Destrutor virtual executa a cadeia derivada -> base via ponteiro base") {
    CoutCapture capture;

    Task* task = new MeetingTask(1, "Alinhamento", 1, 3, 30);
    delete task;

    const std::string output = capture.str();
    const std::string::size_type derived_pos = output.find("~MeetingTask");
    const std::string::size_type base_pos = output.find("~Task");

    REQUIRE(derived_pos != std::string::npos);
    REQUIRE(base_pos != std::string::npos);
    REQUIRE(derived_pos < base_pos);
}

TEST_CASE("Polimorfismo dinamico com vector<unique_ptr<Task>> despacha as derivadas corretas") {
    CoutCapture capture;

    std::vector<std::unique_ptr<Task>> tasks;
    tasks.push_back(std::make_unique<DevelopmentTask>(1, "Implementar polimorfismo", 6, 4, "C++"));
    tasks.push_back(std::make_unique<MeetingTask>(2, "Planejamento da sprint", 1, 5, 60));

    REQUIRE(tasks.at(0)->calculate_priority() == Catch::Approx(24.0));
    REQUIRE(tasks.at(1)->calculate_priority() == Catch::Approx(10.0));

    REQUIRE(tasks.at(0)->format_summary().find("tipo: desenvolvimento") != std::string::npos);
    REQUIRE(tasks.at(1)->format_summary().find("tipo: desenvolvimento") == std::string::npos);

    const Task* highest = find_highest_priority(tasks);
    REQUIRE(highest != nullptr);
    REQUIRE(highest->get_id() == 1);
    REQUIRE(highest->calculate_priority() == Catch::Approx(24.0));

    tasks.clear();
    REQUIRE(tasks.empty());
    REQUIRE(find_highest_priority(tasks) == nullptr);
}

TEST_CASE("Interface pura Reportable e acessada por referencia sem conhecer o tipo concreto") {
    CoutCapture capture;

    DevelopmentTask task(3, "Documentar o gerenciador", 2, 1, "Markdown");
    const std::string task_report = report_via_interface(task);

    REQUIRE(task_report.find("Relatorio da tarefa de desenvolvimento") != std::string::npos);
    REQUIRE(task_report.find("Documentar o gerenciador") != std::string::npos);
    REQUIRE(task_report.find("Markdown") != std::string::npos);

    Project project(500, "Projeto de testes");
    project.add_task(std::make_unique<DevelopmentTask>(4, "Configurar Catch2", 3, 2, "CMake"));

    const std::string project_report = report_via_interface(project);

    REQUIRE(project_report.find("Projeto #500") != std::string::npos);
    REQUIRE(project_report.find("Configurar Catch2") != std::string::npos);
}
