#include "checklist_item.hpp"

#include <iostream>
#include <utility>

ChecklistItem::ChecklistItem(std::string description)
    : description_(std::move(description)), done_(false) {
    std::cout << "ChecklistItem(\"" << description_ << "\") criado\n";
}

ChecklistItem::~ChecklistItem() {
    std::cout << "~ChecklistItem(\"" << description_ << "\") destruido\n";
}

const std::string& ChecklistItem::get_description() const {
    return description_;
}

bool ChecklistItem::get_done() const {
    return done_;
}

bool ChecklistItem::is_valid() const {
    return !description_.empty();
}

void ChecklistItem::mark_done() {
    done_ = true;
}

std::string ChecklistItem::format_status() const {
    return std::string(done_ ? "[x] " : "[ ] ") + description_;
}
