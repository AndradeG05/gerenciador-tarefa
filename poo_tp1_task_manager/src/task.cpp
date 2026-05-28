#include "task.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

Task::Task(int id, std::string title, int estimated_hours)
    : id_(id), title_(std::move(title)), estimated_hours_(estimated_hours), finished_(false) {
    std::cout << "Task(\"" << title_ << "\") criada\n";
}

Task::~Task() {
    std::cout << "~Task(\"" << title_ << "\") destruida\n";
}

int Task::get_id() const {
    return id_;
}

const std::string& Task::get_title() const {
    return title_;
}

int Task::get_estimated_hours() const {
    return estimated_hours_;
}

bool Task::get_finished() const {
    return finished_;
}

std::size_t Task::get_checklist_size() const {
    return checklist_items_.size();
}

void Task::add_checklist_item(std::string description) {
    auto item = std::make_unique<ChecklistItem>(std::move(description));

    if (!item->is_valid()) {
        throw std::invalid_argument("Checklist item invalido: descricao vazia.");
    }

    checklist_items_.push_back(std::move(item));
}

void Task::finish_checklist_item(std::size_t index) {
    if (index >= checklist_items_.size()) {
        throw std::out_of_range("Indice de checklist inexistente.");
    }

    checklist_items_.at(index)->mark_done();
}

double Task::calculate_progress() const {
    if (checklist_items_.empty()) {
        return finished_ ? 100.0 : 0.0;
    }

    std::size_t done_count = 0;
    for (const auto& item : checklist_items_) {
        if (item->get_done()) {
            ++done_count;
        }
    }

    return (static_cast<double>(done_count) / static_cast<double>(checklist_items_.size())) * 100.0;
}

bool Task::can_finish() const {
    return !title_.empty() && estimated_hours_ >= 0 && calculate_progress() == 100.0;
}

void Task::finish() {
    if (!can_finish()) {
        throw std::logic_error("A tarefa ainda nao pode ser finalizada.");
    }

    finished_ = true;
}

std::string Task::format_summary() const {
    std::ostringstream output;
    output << "Task #" << id_ << " - " << title_
           << " | horas: " << estimated_hours_
           << " | progresso: " << std::fixed << std::setprecision(1)
           << calculate_progress() << "%"
           << " | status: " << (finished_ ? "finalizada" : "aberta");
    return output.str();
}
