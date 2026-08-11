#include "task_utils.hpp"

#include <algorithm>

const task* find_highest_priority(const std::vector<std::unique_ptr<task>>& tasks) {
    const auto highest = std::max_element(
        tasks.begin(), tasks.end(), [](const auto& left, const auto& right) {
            if (left == nullptr) {
                return right != nullptr;
            }
            if (right == nullptr) {
                return false;
            }
            return left->calculate_priority() < right->calculate_priority();
        });

    if (highest == tasks.end() || *highest == nullptr) {
        return nullptr;
    }
    return highest->get();
}
