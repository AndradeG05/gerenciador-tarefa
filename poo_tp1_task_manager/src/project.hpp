#ifndef PROJECT_HPP
#define PROJECT_HPP

#include "member.hpp"
#include "task.hpp"

#include <memory>
#include <string>
#include <vector>

class Project {
private:
    int id_;
    std::string name_;
    std::vector<std::unique_ptr<Task>> tasks_;
    std::vector<std::shared_ptr<Member>> members_;

public:
    Project(int id, std::string name);
    ~Project();

    int get_id() const;
    const std::string& get_name() const;
    std::size_t get_task_count() const;
    std::size_t get_member_count() const;

    void add_task(int id, std::string title, int estimated_hours);
    void add_member(const std::shared_ptr<Member>& member);
    Task& get_task(std::size_t index);
    const Task& get_task(std::size_t index) const;
    int calculate_total_hours() const;
    double calculate_project_progress() const;
    std::string format_report() const;
};

#endif
