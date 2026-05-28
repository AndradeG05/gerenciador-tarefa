#include "member.hpp"

#include <iostream>
#include <sstream>
#include <utility>

Member::Member(int id, std::string name)
    : id_(id), name_(std::move(name)), completed_tasks_(0) {
    std::cout << "Member(\"" << name_ << "\") criado\n";
}

Member::~Member() {
    std::cout << "~Member(\"" << name_ << "\") destruido\n";
}

int Member::get_id() const {
    return id_;
}

const std::string& Member::get_name() const {
    return name_;
}

int Member::get_completed_tasks() const {
    return completed_tasks_;
}

bool Member::has_valid_name() const {
    return !name_.empty();
}

void Member::register_completed_task() {
    ++completed_tasks_;
}

std::string Member::format_summary() const {
    std::ostringstream output;
    output << "Member #" << id_ << " - " << name_
           << " | tarefas concluidas: " << completed_tasks_;
    return output.str();
}
