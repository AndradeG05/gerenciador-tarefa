#include "meeting_task.hpp"

#include "domain_error.hpp"

#include <iostream>
#include <utility>

meeting_task::meeting_task(
    int id,
    std::string title,
    int estimated_hours,
    int participants,
    int duration_minutes)
    : task(id, std::move(title), estimated_hours),
      participants_(participants),
      duration_minutes_(duration_minutes) {
    if (participants_ <= 0) {
        throw invalid_task_error{"numero de participantes deve ser positivo"};
    }

    if (duration_minutes_ <= 0) {
        throw invalid_task_error{"duracao deve ser positiva"};
    }

    std::cout << "meeting_task(\"" << get_title() << "\") criada\n";
}

meeting_task::meeting_task(const task_state& state)
    : task(
          state.id,
          state.title,
          state.estimated_hours,
          state.finished,
          state.checklist_items),
      participants_(state.participants),
      duration_minutes_(state.duration_minutes) {
    if (state.type != "meeting") {
        throw invalid_task_error{"tipo incompativel com meeting_task"};
    }
    if (participants_ <= 0 || duration_minutes_ <= 0) {
        throw invalid_task_error{"estado de meeting_task invalido"};
    }
    std::cout << "meeting_task(\"" << get_title() << "\") restaurada\n";
}

meeting_task::~meeting_task() {
    std::cout << "~meeting_task(\"" << get_title() << "\") destruida\n";
}

int meeting_task::get_participants() const {
    return participants_;
}

int meeting_task::get_duration_minutes() const {
    return duration_minutes_;
}

double meeting_task::calculate_priority() const {
    return static_cast<double>(participants_) * (static_cast<double>(duration_minutes_) / 30.0);
}

std::string meeting_task::type_name() const {
    return "meeting";
}

task_state meeting_task::to_state() const {
    task_state state = base_state(type_name());
    state.participants = participants_;
    state.duration_minutes = duration_minutes_;
    return state;
}
