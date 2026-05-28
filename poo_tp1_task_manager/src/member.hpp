#ifndef MEMBER_HPP
#define MEMBER_HPP

#include <string>

class Member {
private:
    int id_;
    std::string name_;
    int completed_tasks_;

public:
    Member(int id, std::string name);
    ~Member();

    int get_id() const;
    const std::string& get_name() const;
    int get_completed_tasks() const;

    bool has_valid_name() const;
    void register_completed_task();
    std::string format_summary() const;
};

#endif
