#ifndef DEVELOPMENT_TASK_HPP
#define DEVELOPMENT_TASK_HPP

#include "reportable.hpp"
#include "task.hpp"

#include <string>

class DevelopmentTask : public Task, public Reportable {
private:
    int complexity_;
    std::string language_;

public:
    DevelopmentTask(int id, std::string title, int estimated_hours, int complexity, std::string language);
    ~DevelopmentTask() override;

    int get_complexity() const;
    const std::string& get_language() const;

    double calculate_priority() const override;
    std::string format_summary() const override;
    std::string format_report() const override;
};

#endif
