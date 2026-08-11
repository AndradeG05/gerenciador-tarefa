#include "app.hpp"

#include "development_task.hpp"
#include "meeting_task.hpp"

#include <memory>
#include <utility>

app::app(project project_value, repository& repository_value)
    : project_(std::move(project_value)), repository_(repository_value) {}

project& app::model() {
    return project_;
}

const project& app::model() const {
    return project_;
}

void app::add_development_task(
    int id,
    std::string title,
    int estimated_hours,
    int complexity,
    std::string language) {
    project_.add_task(std::make_unique<development_task>(
        id,
        std::move(title),
        estimated_hours,
        complexity,
        std::move(language)));
}

void app::add_meeting_task(
    int id,
    std::string title,
    int estimated_hours,
    int participants,
    int duration_minutes) {
    project_.add_task(std::make_unique<meeting_task>(
        id,
        std::move(title),
        estimated_hours,
        participants,
        duration_minutes));
}

void app::remove_task(int id) {
    project_.remove_task(id);
}

priority_result app::process_priorities() const {
    return calculate_priorities_parallel(project_.get_tasks());
}

void app::save() {
    repository_.save(project_.to_state());
}

load_result app::load() {
    load_result result = repository_.load();
    if (const auto* state = std::get_if<project_state>(&result)) {
        project_ = project::from_state(*state);
    }
    return result;
}
