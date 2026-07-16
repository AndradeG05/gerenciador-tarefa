#ifndef PROJECT_HPP
#define PROJECT_HPP

#include "member.hpp"
#include "reportable.hpp"
#include "task.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class Project : public Reportable {
private:
    int id_;
    std::string name_;
    std::vector<std::unique_ptr<Task>> tasks_;
    std::vector<std::shared_ptr<Member>> members_;

public:
    Project(int id, std::string name);
    ~Project() override;

    int get_id() const;
    const std::string& get_name() const;
    std::size_t get_task_count() const;
    std::size_t get_member_count() const;

    void add_task(std::unique_ptr<Task> task);
    void add_member(const std::shared_ptr<Member>& member);
    Task& get_task(std::size_t index);
    const Task& get_task(std::size_t index) const;
    const Task* find_most_urgent_task() const;
    int calculate_total_hours() const;
    double calculate_project_progress() const;
    std::string format_report() const override;
};

#endif
