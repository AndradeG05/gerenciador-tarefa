#ifndef TASK_FACTORY_HPP
#define TASK_FACTORY_HPP

#include "state.hpp"

#include <memory>

class task;

std::unique_ptr<task> make_task(const task_state& state);

#endif
