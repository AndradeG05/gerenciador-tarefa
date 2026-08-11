#include "memory_repository.hpp"

void memory_repository::save(const project_state& state) {
    state_ = state;
}

load_result memory_repository::load() const {
    if (!state_.has_value()) {
        return std::string{"nenhum estado salvo na memoria"};
    }
    return *state_;
}
