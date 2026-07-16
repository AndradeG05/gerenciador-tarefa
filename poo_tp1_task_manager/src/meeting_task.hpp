#ifndef MEETING_TASK_HPP
#define MEETING_TASK_HPP

#include "task.hpp"

#include <string>

class MeetingTask final : public Task {
private:
    int participants_;
    int duration_minutes_;

public:
    MeetingTask(int id, std::string title, int estimated_hours, int participants, int duration_minutes);
    ~MeetingTask() override;

    int get_participants() const;
    int get_duration_minutes() const;

    double calculate_priority() const override;
};

#endif
