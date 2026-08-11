#ifndef STATE_HPP
#define STATE_HPP

#include <string>
#include <vector>

inline constexpr int current_state_version = 1;

struct checklist_item_state {
    std::string description;
    bool done = false;

    bool operator==(const checklist_item_state&) const = default;
};

struct member_state {
    int id = 0;
    std::string name;
    int completed_tasks = 0;

    bool operator==(const member_state&) const = default;
};

struct task_state {
    std::string type;
    int id = 0;
    std::string title;
    int estimated_hours = 0;
    bool finished = false;
    std::vector<checklist_item_state> checklist_items;
    int complexity = 0;
    std::string language;
    int participants = 0;
    int duration_minutes = 0;

    bool operator==(const task_state&) const = default;
};

struct project_state {
    int version = current_state_version;
    int id = 0;
    std::string name;
    std::vector<member_state> members;
    std::vector<task_state> tasks;

    bool operator==(const project_state&) const = default;
};

#endif
