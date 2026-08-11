#ifndef APP_HPP
#define APP_HPP

#include "concurrent_task_processor.hpp"
#include "project.hpp"
#include "repository.hpp"

#include <string>

class app {
private:
    project project_;
    repository& repository_;

public:
    app(project project_value, repository& repository_value);

    project& model();
    const project& model() const;
    void add_development_task(
        int id,
        std::string title,
        int estimated_hours,
        int complexity,
        std::string language);
    void add_meeting_task(
        int id,
        std::string title,
        int estimated_hours,
        int participants,
        int duration_minutes);
    void remove_task(int id);
    priority_result process_priorities() const;
    void save();
    load_result load();
};

#endif
