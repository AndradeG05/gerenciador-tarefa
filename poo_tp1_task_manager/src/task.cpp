#include "task.hpp"

#include "domain_error.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

task::task(int id, std::string title, int estimated_hours)
    : task{id, std::move(title), estimated_hours, false, {}} {}

task::task(
    int id,
    std::string title,
    int estimated_hours,
    bool finished,
    const std::vector<checklist_item_state>& checklist_items)
    : id_(id),
      title_(std::move(title)),
      estimated_hours_(estimated_hours),
      finished_(finished) {
    if (id_ <= 0) {
        throw invalid_task_error{"id deve ser positivo"};
    }
    if (title_.empty()) {
        throw invalid_task_error{"titulo vazio"};
    }
    if (estimated_hours_ < 0) {
        throw invalid_task_error{"horas estimadas negativas"};
    }
    for (const auto& item : checklist_items) {
        add_checklist_item(item.description, item.done);
    }
    std::cout << "task(\"" << title_ << "\") criada\n";
}

task::~task() {
    std::cout << "~task(\"" << title_ << "\") destruida\n";
}

int task::get_id() const {
    return id_;
}

const std::string& task::get_title() const {
    return title_;
}

int task::get_estimated_hours() const {
    return estimated_hours_;
}

bool task::get_finished() const {
    return finished_;
}

std::size_t task::get_checklist_size() const {
    return checklist_items_.size();
}

const std::vector<std::unique_ptr<checklist_item>>& task::get_checklist_items() const {
    return checklist_items_;
}

void task::add_checklist_item(std::string description, bool done) {
    auto item = std::make_unique<checklist_item>(std::move(description), done);

    if (!item->is_valid()) {
        throw invalid_task_error{"descricao de checklist vazia"};
    }

    checklist_items_.push_back(std::move(item));
}

void task::finish_checklist_item(std::size_t index) {
    if (index >= checklist_items_.size()) {
        throw task_not_found_error{static_cast<int>(index)};
    }

    checklist_items_.at(index)->mark_done();
}

double task::calculate_progress() const {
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

bool task::can_finish() const {
    return !title_.empty() && estimated_hours_ >= 0 && calculate_progress() == 100.0;
}

void task::finish() {
    if (!can_finish()) {
        throw invalid_task_error{"checklist incompleto"};
    }

    finished_ = true;
}

task_state task::base_state(std::string type) const {
    task_state state;
    state.type = std::move(type);
    state.id = id_;
    state.title = title_;
    state.estimated_hours = estimated_hours_;
    state.finished = finished_;
    for (const auto& item : checklist_items_) {
        state.checklist_items.push_back(
            checklist_item_state{item->get_description(), item->get_done()});
    }
    return state;
}

std::string task::format_summary() const {
    std::ostringstream output;
    output << "task #" << id_ << " - " << title_
           << " | horas: " << estimated_hours_
           << " | progresso: " << std::fixed << std::setprecision(1)
           << calculate_progress() << "%"
           << " | status: " << (finished_ ? "finalizada" : "aberta");
    return output.str();
}
