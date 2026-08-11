#ifndef MEMBER_HPP
#define MEMBER_HPP

#include "state.hpp"

#include <string>

class member {
private:
    int id_;
    std::string name_;
    int completed_tasks_;

public:
    member(int id, std::string name, int completed_tasks = 0);
    ~member();

    int get_id() const;
    const std::string& get_name() const;
    int get_completed_tasks() const;

    bool has_valid_name() const;
    void register_completed_task();
    std::string format_summary() const;
    member_state to_state() const;
};

#endif
