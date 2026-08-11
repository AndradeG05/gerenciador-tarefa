#ifndef ENTITY_REGISTRY_HPP
#define ENTITY_REGISTRY_HPP

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <functional>
#include <optional>
#include <vector>

template <typename value_type>
concept identifiable = requires(const value_type& value) {
    { value.get_id() } -> std::convertible_to<int>;
};

template <identifiable value_type>
class entity_registry {
private:
    std::vector<std::reference_wrapper<const value_type>> items_;

public:
    void add(const value_type& item) {
        items_.push_back(std::cref(item));
    }

    const value_type& at(std::size_t index) const {
        return items_.at(index).get();
    }

    std::size_t size() const noexcept {
        return items_.size();
    }

    std::optional<std::reference_wrapper<const value_type>> find(int id) const {
        const auto found = std::find_if(
            items_.begin(), items_.end(),
            [id](const auto& item) { return item.get().get_id() == id; });

        if (found == items_.end()) {
            return std::nullopt;
        }
        return *found;
    }
};

#endif
