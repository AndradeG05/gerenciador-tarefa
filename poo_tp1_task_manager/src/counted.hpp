#ifndef COUNTED_HPP
#define COUNTED_HPP

#include <cstddef>

template <typename derived>
class counted {
private:
    static inline std::size_t count_ = 0;

public:
    counted() noexcept {
        ++count_;
    }

    counted(const counted&) noexcept {
        ++count_;
    }

    counted(counted&&) noexcept {
        ++count_;
    }

    ~counted() {
        --count_;
    }

    static std::size_t alive() noexcept {
        return count_;
    }
};

#endif
