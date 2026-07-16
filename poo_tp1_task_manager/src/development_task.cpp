#include "development_task.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

DevelopmentTask::DevelopmentTask(int id, std::string title, int estimated_hours, int complexity, std::string language)
    : Task(id, std::move(title), estimated_hours), complexity_(complexity), language_(std::move(language)) {
    if (complexity_ < 1 || complexity_ > 5) {
        throw std::invalid_argument("Tarefa de desenvolvimento invalida: complexidade deve estar entre 1 e 5.");
    }

    if (language_.empty()) {
        throw std::invalid_argument("Tarefa de desenvolvimento invalida: linguagem vazia.");
    }

    std::cout << "DevelopmentTask(\"" << get_title() << "\") criada\n";
}

DevelopmentTask::~DevelopmentTask() {
    std::cout << "~DevelopmentTask(\"" << get_title() << "\") destruida\n";
}

int DevelopmentTask::get_complexity() const {
    return complexity_;
}

const std::string& DevelopmentTask::get_language() const {
    return language_;
}

double DevelopmentTask::calculate_priority() const {
    return static_cast<double>(get_estimated_hours()) * static_cast<double>(complexity_);
}

std::string DevelopmentTask::format_summary() const {
    std::ostringstream output;
    output << Task::format_summary()
           << " | tipo: desenvolvimento (" << language_
           << ", complexidade " << complexity_ << ")";
    return output.str();
}

std::string DevelopmentTask::format_report() const {
    std::ostringstream output;
    output << "Relatorio da tarefa de desenvolvimento #" << get_id() << " - " << get_title() << '\n'
           << "  linguagem: " << language_ << '\n'
           << "  complexidade: " << complexity_ << '\n'
           << "  horas estimadas: " << get_estimated_hours() << '\n'
           << "  progresso: " << std::fixed << std::setprecision(1) << calculate_progress() << "%\n"
           << "  prioridade: " << std::fixed << std::setprecision(1) << calculate_priority() << '\n';
    return output.str();
}
