#pragma once

#include <cstdint>

template <typename T>
struct Handle {
    std::uint32_t id = 0;

    constexpr bool IsValid() const noexcept { return id != 0; }

    friend constexpr bool operator==(const Handle &lhs, const Handle &rhs) noexcept = default;
};
