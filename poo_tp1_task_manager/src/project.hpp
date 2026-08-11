#ifndef PROJECT_HPP
#define PROJECT_HPP

#include "member.hpp"
#include "reportable.hpp"
#include "task.hpp"

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class project : public reportable {
private:
    int id_;
    std::string name_;
    std::vector<std::unique_ptr<task>> tasks_;
    std::map<int, std::shared_ptr<member>> members_;

public:
    project(int id, std::string name);
    ~project() override;

    project(const project&) = delete;
    project& operator=(const project&) = delete;
    project(project&&) noexcept = default;
    project& operator=(project&&) noexcept = default;

    int get_id() const;
    const std::string& get_name() const;
    std::size_t get_task_count() const;
    std::size_t get_member_count() const;

    void add_task(std::unique_ptr<task> item);
    void add_member(const std::shared_ptr<member>& item);
    void remove_task(int id);
    task& get_task(std::size_t index);
    const task& get_task(std::size_t index) const;
    std::optional<std::reference_wrapper<const task>> find_task_by_id(int id) const;
    const task* find_most_urgent_task() const;
    int calculate_total_hours() const;
    double calculate_project_progress() const;
    std::size_t count_high_priority_tasks(double limit) const;
    std::vector<const task*> tasks_sorted_by_priority() const;
    const std::vector<std::unique_ptr<task>>& get_tasks() const;
    const std::map<int, std::shared_ptr<member>>& get_members() const;
    project_state to_state() const;
    static project from_state(const project_state& state);
    std::string format_report() const override;
};

#endif
