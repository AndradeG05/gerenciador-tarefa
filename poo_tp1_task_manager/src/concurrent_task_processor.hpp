#ifndef CONCURRENT_TASK_PROCESSOR_HPP
#define CONCURRENT_TASK_PROCESSOR_HPP

#include "task.hpp"

#include <map>
#include <memory>
#include <vector>

using priority_result = std::map<int, double>;

priority_result calculate_priorities_serial(
    const std::vector<std::unique_ptr<task>>& tasks);
priority_result calculate_priorities_parallel(
    const std::vector<std::unique_ptr<task>>& tasks);

#endif
