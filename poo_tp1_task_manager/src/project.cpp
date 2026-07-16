#include "project.hpp"

#include "task_utils.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

Project::Project(int id, std::string name)
    : id_(id), name_(std::move(name)) {
    std::cout << "Project(\"" << name_ << "\") criado\n";
}

Project::~Project() {
    std::cout << "~Project(\"" << name_ << "\") destruido\n";
}

int Project::get_id() const {
    return id_;
}

const std::string& Project::get_name() const {
    return name_;
}

std::size_t Project::get_task_count() const {
    return tasks_.size();
}

std::size_t Project::get_member_count() const {
    return members_.size();
}

void Project::add_task(std::unique_ptr<Task> task) {
    if (task == nullptr) {
        throw std::invalid_argument("Tarefa invalida: ponteiro nulo.");
    }

    if (task->get_title().empty()) {
        throw std::invalid_argument("Tarefa invalida: titulo vazio.");
    }

    if (task->get_estimated_hours() < 0) {
        throw std::invalid_argument("Tarefa invalida: horas estimadas negativas.");
    }

    tasks_.push_back(std::move(task));
}

void Project::add_member(const std::shared_ptr<Member>& member) {
    if (member == nullptr || !member->has_valid_name()) {
        throw std::invalid_argument("Membro invalido para agregacao.");
    }

    members_.push_back(member);
}

Task& Project::get_task(std::size_t index) {
    if (index >= tasks_.size()) {
        throw std::out_of_range("Indice de tarefa inexistente.");
    }

    return *tasks_.at(index);
}

const Task& Project::get_task(std::size_t index) const {
    if (index >= tasks_.size()) {
        throw std::out_of_range("Indice de tarefa inexistente.");
    }

    return *tasks_.at(index);
}

const Task* Project::find_most_urgent_task() const {
    return find_highest_priority(tasks_);
}

int Project::calculate_total_hours() const {
    int total = 0;
    for (const auto& task : tasks_) {
        total += task->get_estimated_hours();
    }
    return total;
}

double Project::calculate_project_progress() const {
    if (tasks_.empty()) {
        return 0.0;
    }

    double total_progress = 0.0;
    for (const auto& task : tasks_) {
        total_progress += task->calculate_progress();
    }

    return total_progress / static_cast<double>(tasks_.size());
}

std::string Project::format_report() const {
    std::ostringstream output;
    output << "Projeto #" << id_ << " - " << name_ << '\n'
           << "Membros agregados: " << members_.size() << '\n'
           << "Tarefas compostas: " << tasks_.size() << '\n'
           << "Horas totais: " << calculate_total_hours() << '\n'
           << "Progresso medio: " << std::fixed << std::setprecision(1)
           << calculate_project_progress() << "%\n";

    for (const auto& member : members_) {
        output << "  - " << member->format_summary() << '\n';
    }

    for (const auto& task : tasks_) {
        output << "  - " << task->format_summary() << '\n';
    }

    const Task* most_urgent = find_most_urgent_task();
    if (most_urgent != nullptr) {
        output << "Tarefa mais prioritaria: " << most_urgent->get_title()
               << " (" << std::fixed << std::setprecision(1)
               << most_urgent->calculate_priority() << ")\n";
    }

    return output.str();
}
