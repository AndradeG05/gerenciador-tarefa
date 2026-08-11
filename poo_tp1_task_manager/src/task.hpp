#ifndef TASK_HPP
#define TASK_HPP

#include "checklist_item.hpp"
#include "state.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class task {
private:
    int id_;
    std::string title_;
    int estimated_hours_;
    bool finished_;
    std::vector<std::unique_ptr<checklist_item>> checklist_items_;

protected:
    task(
        int id,
        std::string title,
        int estimated_hours,
        bool finished,
        const std::vector<checklist_item_state>& checklist_items);

    task_state base_state(std::string type) const;

public:
    task(int id, std::string title, int estimated_hours);
    virtual ~task();

    task(const task&) = delete;
    task& operator=(const task&) = delete;
    task(task&&) noexcept = default;
    task& operator=(task&&) noexcept = default;

    int get_id() const;
    const std::string& get_title() const;
    int get_estimated_hours() const;
    bool get_finished() const;
    std::size_t get_checklist_size() const;
    const std::vector<std::unique_ptr<checklist_item>>& get_checklist_items() const;

    void add_checklist_item(std::string description, bool done = false);
    void finish_checklist_item(std::size_t index);
    double calculate_progress() const;
    bool can_finish() const;
    void finish();

    virtual double calculate_priority() const = 0;
    virtual std::string type_name() const = 0;
    virtual task_state to_state() const = 0;
    virtual std::string format_summary() const;
};

#endif
