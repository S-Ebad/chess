#pragma once

#include <cstddef>

namespace chess::constants {

inline constexpr int BOARD_SIZE = 8;
inline constexpr size_t SQUARE_COUNT = static_cast<size_t>(BOARD_SIZE) * BOARD_SIZE;

} // namespace chess::constants
