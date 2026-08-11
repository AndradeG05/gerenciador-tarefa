#include "development_task.hpp"

#include "domain_error.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

development_task::development_task(
    int id,
    std::string title,
    int estimated_hours,
    int complexity,
    std::string language)
    : task(id, std::move(title), estimated_hours),
      complexity_(complexity),
      language_(std::move(language)) {
    if (complexity_ < 1 || complexity_ > 5) {
        throw invalid_task_error{"complexidade deve estar entre 1 e 5"};
    }

    if (language_.empty()) {
        throw invalid_task_error{"linguagem vazia"};
    }

    std::cout << "development_task(\"" << get_title() << "\") criada\n";
}

development_task::development_task(const task_state& state)
    : task(
          state.id,
          state.title,
          state.estimated_hours,
          state.finished,
          state.checklist_items),
      complexity_(state.complexity),
      language_(state.language) {
    if (state.type != "development") {
        throw invalid_task_error{"tipo incompativel com development_task"};
    }
    if (complexity_ < 1 || complexity_ > 5 || language_.empty()) {
        throw invalid_task_error{"estado de development_task invalido"};
    }
    std::cout << "development_task(\"" << get_title() << "\") restaurada\n";
}

development_task::~development_task() {
    std::cout << "~development_task(\"" << get_title() << "\") destruida\n";
}

int development_task::get_complexity() const {
    return complexity_;
}

const std::string& development_task::get_language() const {
    return language_;
}

double development_task::calculate_priority() const {
    return static_cast<double>(get_estimated_hours()) * static_cast<double>(complexity_);
}

std::string development_task::type_name() const {
    return "development";
}

task_state development_task::to_state() const {
    task_state state = base_state(type_name());
    state.complexity = complexity_;
    state.language = language_;
    return state;
}

std::string development_task::format_summary() const {
    std::ostringstream output;
    output << task::format_summary()
           << " | tipo: desenvolvimento (" << language_
           << ", complexidade " << complexity_ << ")";
    return output.str();
}

std::string development_task::format_report() const {
    std::ostringstream output;
    output << "Relatorio da tarefa de desenvolvimento #" << get_id() << " - " << get_title() << '\n'
           << "  linguagem: " << language_ << '\n'
           << "  complexidade: " << complexity_ << '\n'
           << "  horas estimadas: " << get_estimated_hours() << '\n'
           << "  progresso: " << std::fixed << std::setprecision(1) << calculate_progress() << "%\n"
           << "  prioridade: " << std::fixed << std::setprecision(1) << calculate_priority() << '\n';
    return output.str();
}
