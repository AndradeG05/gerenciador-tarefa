#ifndef REPOSITORY_HPP
#define REPOSITORY_HPP

#include "state.hpp"

#include <string>
#include <variant>

using load_result = std::variant<project_state, std::string>;

class repository {
public:
    virtual void save(const project_state& state) = 0;
    virtual load_result load() const = 0;
    virtual ~repository() = default;
};

#endif
