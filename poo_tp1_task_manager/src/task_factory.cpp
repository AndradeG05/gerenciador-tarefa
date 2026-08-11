#include "task_factory.hpp"

#include "development_task.hpp"
#include "domain_error.hpp"
#include "meeting_task.hpp"
#include "task.hpp"

std::unique_ptr<task> make_task(const task_state& state) {
    if (state.type == "development") {
        return std::make_unique<development_task>(state);
    }
    if (state.type == "meeting") {
        return std::make_unique<meeting_task>(state);
    }
    throw persistence_error{"tipo de tarefa desconhecido: " + state.type};
}
