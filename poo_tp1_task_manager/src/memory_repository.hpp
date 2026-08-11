#ifndef MEMORY_REPOSITORY_HPP
#define MEMORY_REPOSITORY_HPP

#include "repository.hpp"

#include <optional>

class memory_repository final : public repository {
private:
    std::optional<project_state> state_;

public:
    void save(const project_state& state) override;
    load_result load() const override;
};

#endif
