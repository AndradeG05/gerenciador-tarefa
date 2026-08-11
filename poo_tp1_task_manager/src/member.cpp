#include "member.hpp"

#include "domain_error.hpp"

#include <iostream>
#include <sstream>
#include <utility>

member::member(int id, std::string name, int completed_tasks)
    : id_(id), name_(std::move(name)), completed_tasks_(completed_tasks) {
    if (id_ <= 0) {
        throw invalid_member_error{"id deve ser positivo"};
    }
    if (name_.empty()) {
        throw invalid_member_error{"nome vazio"};
    }
    if (completed_tasks_ < 0) {
        throw invalid_member_error{"tarefas concluidas negativas"};
    }
    std::cout << "member(\"" << name_ << "\") criado\n";
}

member::~member() {
    std::cout << "~member(\"" << name_ << "\") destruido\n";
}

int member::get_id() const {
    return id_;
}

const std::string& member::get_name() const {
    return name_;
}

int member::get_completed_tasks() const {
    return completed_tasks_;
}

bool member::has_valid_name() const {
    return !name_.empty();
}

void member::register_completed_task() {
    ++completed_tasks_;
}

std::string member::format_summary() const {
    std::ostringstream output;
    output << "member #" << id_ << " - " << name_
           << " | tarefas concluidas: " << completed_tasks_;
    return output.str();
}

member_state member::to_state() const {
    return member_state{id_, name_, completed_tasks_};
}
