#ifndef DEVELOPMENT_TASK_HPP
#define DEVELOPMENT_TASK_HPP

#include "reportable.hpp"
#include "task.hpp"
#include "counted.hpp"

#include <string>

class development_task : public task, public reportable, public counted<development_task> {
private:
    int complexity_;
    std::string language_;

public:
    development_task(int id, std::string title, int estimated_hours, int complexity, std::string language);
    explicit development_task(const task_state& state);
    ~development_task() override;

    int get_complexity() const;
    const std::string& get_language() const;

    double calculate_priority() const override;
    std::string type_name() const override;
    task_state to_state() const override;
    std::string format_summary() const override;
    std::string format_report() const override;
};

#endif
