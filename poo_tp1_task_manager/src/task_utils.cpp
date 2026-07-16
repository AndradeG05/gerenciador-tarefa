#include "task_utils.hpp"

const Task* find_highest_priority(const std::vector<std::unique_ptr<Task>>& tasks) {
    const Task* highest = nullptr;

    for (const auto& task : tasks) {
        if (task == nullptr) {
            continue;
        }

        if (highest == nullptr || task->calculate_priority() > highest->calculate_priority()) {
            highest = task.get();
        }
    }

    return highest;
}
