#include "checklist_item.hpp"

#include <iostream>
#include <utility>

checklist_item::checklist_item(std::string description, bool done)
    : description_(std::move(description)), done_(done) {
    std::cout << "checklist_item(\"" << description_ << "\") criado\n";
}

checklist_item::~checklist_item() {
    std::cout << "~checklist_item(\"" << description_ << "\") destruido\n";
}

const std::string& checklist_item::get_description() const {
    return description_;
}

bool checklist_item::get_done() const {
    return done_;
}

bool checklist_item::is_valid() const {
    return !description_.empty();
}

void checklist_item::mark_done() {
    done_ = true;
}

std::string checklist_item::format_status() const {
    return std::string(done_ ? "[x] " : "[ ] ") + description_;
}
