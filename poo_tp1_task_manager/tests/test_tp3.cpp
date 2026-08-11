#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "app.hpp"
#include "concurrent_task_processor.hpp"
#include "development_task.hpp"
#include "domain_error.hpp"
#include "entity_registry.hpp"
#include "meeting_task.hpp"
#include "memory_repository.hpp"
#include "project.hpp"
#include "serialization.hpp"

#include <memory>
#include <string>
#include <variant>

namespace {

project sample_project() {
    project model{101, "Sistema academico"};
    model.add_member(std::make_shared<member>(1, "Ana"));
    model.add_member(std::make_shared<member>(2, "Bruno"));
    model.add_task(std::make_unique<development_task>(
        10, "Implementar serializacao", 4, 3, "C++"));
    model.add_task(std::make_unique<meeting_task>(
        11, "Planejamento", 1, 5, 60));
    return model;
}

}

static_assert(identifiable<member>);
static_assert(identifiable<task>);
static_assert(!identifiable<int>);

TEST_CASE("Q1: template e concept aceitam entidades identificaveis") {
    member ana{1, "Ana"};
    development_task implementation{2, "Implementar", 4, 3, "C++"};

    entity_registry<member> members;
    entity_registry<task> tasks;
    members.add(ana);
    tasks.add(implementation);

    REQUIRE(members.size() == 1);
    REQUIRE(tasks.size() == 1);
    REQUIRE(members.find(1).has_value());
    REQUIRE(tasks.find(2).has_value());
    REQUIRE_FALSE(tasks.find(999).has_value());
}

TEST_CASE("Q1: CRTP conta instancias sem estado global externo") {
    const auto development_before = development_task::alive();
    const auto meeting_before = meeting_task::alive();
    {
        development_task implementation{1, "Implementar", 4, 3, "C++"};
        meeting_task planning{2, "Planejar", 1, 4, 30};
        REQUIRE(development_task::alive() == development_before + 1);
        REQUIRE(meeting_task::alive() == meeting_before + 1);
    }
    REQUIRE(development_task::alive() == development_before);
    REQUIRE(meeting_task::alive() == meeting_before);
}

TEST_CASE("Q2: excecao pela base e optional nos dois casos") {
    REQUIRE_THROWS_AS(
        development_task(1, "", 4, 3, "C++"),
        domain_error);

    project model = sample_project();
    const auto found = model.find_task_by_id(10);
    const auto missing = model.find_task_by_id(999);

    REQUIRE(found.has_value());
    REQUIRE(found->get().get_title() == "Implementar serializacao");
    REQUIRE_FALSE(missing.has_value());
    REQUIRE_THROWS_AS(model.remove_task(999), domain_error);
}

TEST_CASE("Q2: variant representa estado ou mensagem de erro") {
    memory_repository repository;
    const load_result empty = repository.load();
    REQUIRE(std::holds_alternative<std::string>(empty));

    const project_state original = sample_project().to_state();
    repository.save(original);
    const load_result loaded = repository.load();

    REQUIRE(std::holds_alternative<project_state>(loaded));
    REQUIRE(std::get<project_state>(loaded) == original);
}

TEST_CASE("Q4: serializacao JSON preserva versao tipo e estado") {
    const project_state original = sample_project().to_state();
    const nlohmann::json document = original;
    const project_state restored = document.get<project_state>();

    REQUIRE(document.at("version").get<int>() == current_state_version);
    REQUIRE(document.at("tasks").at(0).at("type") == "development");
    REQUIRE(document.at("tasks").at(1).at("type") == "meeting");
    REQUIRE(restored == original);
}

TEST_CASE("Q4: DIP usa memory_repository sem criar arquivo") {
    memory_repository repository;
    project model = sample_project();
    const project_state original = model.to_state();
    app core{std::move(model), repository};

    core.save();
    const load_result loaded = core.load();

    REQUIRE(std::holds_alternative<project_state>(loaded));
    REQUIRE(core.model().to_state() == original);
}

TEST_CASE("Q3: algoritmos STL e concorrencia produzem o mesmo resultado") {
    project model = sample_project();

    REQUIRE(model.calculate_total_hours() == 5);
    REQUIRE(model.count_high_priority_tasks(10.0) == 1);
    REQUIRE(model.tasks_sorted_by_priority().front()->get_id() == 10);

    const priority_result serial = calculate_priorities_serial(model.get_tasks());
    const priority_result parallel = calculate_priorities_parallel(model.get_tasks());
    REQUIRE(parallel == serial);
    REQUIRE(parallel.at(10) == Catch::Approx(12.0));
    REQUIRE(parallel.at(11) == Catch::Approx(10.0));
}
