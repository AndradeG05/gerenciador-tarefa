#include "concurrent_task_processor.hpp"

#include <future>
#include <mutex>

priority_result calculate_priorities_serial(
    const std::vector<std::unique_ptr<task>>& tasks) {
    priority_result result;
    for (const auto& item : tasks) {
        if (item != nullptr) {
            result.emplace(item->get_id(), item->calculate_priority());
        }
    }
    return result;
}

priority_result calculate_priorities_parallel(
    const std::vector<std::unique_ptr<task>>& tasks) {
    priority_result result;
    std::mutex result_mutex;
    std::vector<std::future<void>> futures;
    futures.reserve(tasks.size());

    for (const auto& item : tasks) {
        const task* item_ptr = item.get();
        if (item_ptr == nullptr) {
            continue;
        }
        futures.push_back(std::async(
            std::launch::async,
            [item_ptr, &result, &result_mutex] {
                const double priority = item_ptr->calculate_priority();
                std::lock_guard<std::mutex> lock{result_mutex};
                result.emplace(item_ptr->get_id(), priority);
            }));
    }

    for (auto& future : futures) {
        future.get();
    }
    return result;
}
