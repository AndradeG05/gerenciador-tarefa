#include "project.hpp"

#include "domain_error.hpp"
#include "task_factory.hpp"
#include "task_utils.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <numeric>
#include <sstream>
#include <utility>

project::project(int id, std::string name)
    : id_(id), name_(std::move(name)) {
    if (id_ <= 0) {
        throw domain_error{"projeto invalido: id deve ser positivo"};
    }
    if (name_.empty()) {
        throw domain_error{"projeto invalido: nome vazio"};
    }
    std::cout << "project(\"" << name_ << "\") criado\n";
}

project::~project() {
    std::cout << "~project(\"" << name_ << "\") destruido\n";
}

int project::get_id() const {
    return id_;
}

const std::string& project::get_name() const {
    return name_;
}

std::size_t project::get_task_count() const {
    return tasks_.size();
}

std::size_t project::get_member_count() const {
    return members_.size();
}

void project::add_task(std::unique_ptr<task> item) {
    if (item == nullptr) {
        throw invalid_task_error{"ponteiro nulo"};
    }
    if (find_task_by_id(item->get_id()).has_value()) {
        throw invalid_task_error{"id duplicado"};
    }
    tasks_.push_back(std::move(item));
}

void project::add_member(const std::shared_ptr<member>& item) {
    if (item == nullptr || !item->has_valid_name()) {
        throw invalid_member_error{"referencia nula ou nome vazio"};
    }
    const auto [position, inserted] = members_.emplace(item->get_id(), item);
    static_cast<void>(position);
    if (!inserted) {
        throw invalid_member_error{"id duplicado"};
    }
}

void project::remove_task(int id) {
    const auto found = std::find_if(
        tasks_.begin(), tasks_.end(),
        [id](const auto& item) { return item != nullptr && item->get_id() == id; });
    if (found == tasks_.end()) {
        throw task_not_found_error{id};
    }
    tasks_.erase(found);
}

task& project::get_task(std::size_t index) {
    if (index >= tasks_.size()) {
        throw task_not_found_error{static_cast<int>(index)};
    }

    return *tasks_.at(index);
}

const task& project::get_task(std::size_t index) const {
    if (index >= tasks_.size()) {
        throw task_not_found_error{static_cast<int>(index)};
    }

    return *tasks_.at(index);
}

std::optional<std::reference_wrapper<const task>> project::find_task_by_id(int id) const {
    const auto found = std::find_if(
        tasks_.begin(), tasks_.end(),
        [id](const auto& item) { return item != nullptr && item->get_id() == id; });
    if (found == tasks_.end()) {
        return std::nullopt;
    }
    return std::cref(**found);
}

const task* project::find_most_urgent_task() const {
    return find_highest_priority(tasks_);
}

int project::calculate_total_hours() const {
    return std::accumulate(
        tasks_.begin(), tasks_.end(), 0,
        [](int total, const auto& item) {
            return total + (item == nullptr ? 0 : item->get_estimated_hours());
        });
}

double project::calculate_project_progress() const {
    if (tasks_.empty()) {
        return 0.0;
    }

    const double total_progress = std::accumulate(
        tasks_.begin(), tasks_.end(), 0.0,
        [](double total, const auto& item) {
            return total + (item == nullptr ? 0.0 : item->calculate_progress());
        });

    return total_progress / static_cast<double>(tasks_.size());
}

std::size_t project::count_high_priority_tasks(double limit) const {
    return static_cast<std::size_t>(std::count_if(
        tasks_.begin(), tasks_.end(),
        [limit](const auto& item) {
            return item != nullptr && item->calculate_priority() > limit;
        }));
}

std::vector<const task*> project::tasks_sorted_by_priority() const {
    std::vector<const task*> result;
    result.reserve(tasks_.size());
    std::transform(
        tasks_.begin(), tasks_.end(), std::back_inserter(result),
        [](const auto& item) { return item.get(); });
    std::sort(result.begin(), result.end(), [](const task* left, const task* right) {
        if (left == nullptr) {
            return false;
        }
        if (right == nullptr) {
            return true;
        }
        return left->calculate_priority() > right->calculate_priority();
    });
    return result;
}

const std::vector<std::unique_ptr<task>>& project::get_tasks() const {
    return tasks_;
}

const std::map<int, std::shared_ptr<member>>& project::get_members() const {
    return members_;
}

project_state project::to_state() const {
    project_state state;
    state.id = id_;
    state.name = name_;
    for (const auto& entry : members_) {
        state.members.push_back(entry.second->to_state());
    }
    for (const auto& item : tasks_) {
        state.tasks.push_back(item->to_state());
    }
    return state;
}

project project::from_state(const project_state& state) {
    project restored{state.id, state.name};
    for (const auto& item : state.members) {
        restored.add_member(std::make_shared<member>(
            item.id, item.name, item.completed_tasks));
    }
    for (const auto& item : state.tasks) {
        restored.add_task(make_task(item));
    }
    return restored;
}

std::string project::format_report() const {
    std::ostringstream output;
    output << "Projeto #" << id_ << " - " << name_ << '\n'
           << "Membros agregados: " << members_.size() << '\n'
           << "Tarefas compostas: " << tasks_.size() << '\n'
           << "Horas totais: " << calculate_total_hours() << '\n'
           << "Progresso medio: " << std::fixed << std::setprecision(1)
           << calculate_project_progress() << "%\n";

    for (const auto& entry : members_) {
        output << "  - " << entry.second->format_summary() << '\n';
    }

    for (const auto& item : tasks_) {
        output << "  - " << item->format_summary() << '\n';
    }

    const task* most_urgent = find_most_urgent_task();
    if (most_urgent != nullptr) {
        output << "Tarefa mais prioritaria: " << most_urgent->get_title()
               << " (" << std::fixed << std::setprecision(1)
               << most_urgent->calculate_priority() << ")\n";
    }

    return output.str();
}
