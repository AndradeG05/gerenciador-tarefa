#ifndef TASK_UTILS_HPP
#define TASK_UTILS_HPP

#include "task.hpp"

#include <memory>
#include <vector>

const task* find_highest_priority(const std::vector<std::unique_ptr<task>>& tasks);

#endif
