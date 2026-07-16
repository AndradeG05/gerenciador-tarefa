#include "meeting_task.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

MeetingTask::MeetingTask(int id, std::string title, int estimated_hours, int participants, int duration_minutes)
    : Task(id, std::move(title), estimated_hours), participants_(participants), duration_minutes_(duration_minutes) {
    if (participants_ <= 0) {
        throw std::invalid_argument("Reuniao invalida: numero de participantes deve ser positivo.");
    }

    if (duration_minutes_ <= 0) {
        throw std::invalid_argument("Reuniao invalida: duracao deve ser positiva.");
    }

    std::cout << "MeetingTask(\"" << get_title() << "\") criada\n";
}

MeetingTask::~MeetingTask() {
    std::cout << "~MeetingTask(\"" << get_title() << "\") destruida\n";
}

int MeetingTask::get_participants() const {
    return participants_;
}

int MeetingTask::get_duration_minutes() const {
    return duration_minutes_;
}

double MeetingTask::calculate_priority() const {
    return static_cast<double>(participants_) * (static_cast<double>(duration_minutes_) / 30.0);
}
