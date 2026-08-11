#ifndef MEETING_TASK_HPP
#define MEETING_TASK_HPP

#include "task.hpp"
#include "counted.hpp"

#include <string>

class meeting_task final : public task, public counted<meeting_task> {
private:
    int participants_;
    int duration_minutes_;

public:
    meeting_task(int id, std::string title, int estimated_hours, int participants, int duration_minutes);
    explicit meeting_task(const task_state& state);
    ~meeting_task() override;

    int get_participants() const;
    int get_duration_minutes() const;

    double calculate_priority() const override;
    std::string type_name() const override;
    task_state to_state() const override;
};

#endif
