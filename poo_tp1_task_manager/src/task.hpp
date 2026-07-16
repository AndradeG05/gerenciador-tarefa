#ifndef TASK_HPP
#define TASK_HPP

#include "checklist_item.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Task {
private:
    int id_;
    std::string title_;
    int estimated_hours_;
    bool finished_;
    std::vector<std::unique_ptr<ChecklistItem>> checklist_items_;

public:
    Task(int id, std::string title, int estimated_hours);
    virtual ~Task();

    int get_id() const;
    const std::string& get_title() const;
    int get_estimated_hours() const;
    bool get_finished() const;
    std::size_t get_checklist_size() const;

    void add_checklist_item(std::string description);
    void finish_checklist_item(std::size_t index);
    double calculate_progress() const;
    bool can_finish() const;
    void finish();

    virtual double calculate_priority() const = 0;
    virtual std::string format_summary() const;
};

#endif
