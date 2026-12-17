#pragma once

#include "engine/assert.hpp"
#include "engine/constants.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>

namespace chess {
// clang-format off
enum class File : std::uint8_t {
  A, B, C, D, E, F, G, H
};

enum class Rank : std::uint8_t {
  R1, R2, R3, R4, R5, R6, R7, R8
};
// clang-format on

class Square {
public:
  Square(File file, Rank rank) : m_file{file}, m_rank{rank} {
  }

  [[nodiscard]]
  constexpr std::optional<Square> offset(int df, int dr) const {
    const int f = std::to_underlying(m_file) + df;
    const int r = std::to_underlying(m_rank) + dr;

    if (f < 0 || f >= constants::BOARD_SIZE || r < 0 || r >= constants::BOARD_SIZE) {
      return std::nullopt;
    }

    return Square{
        static_cast<File>(f),
        static_cast<Rank>(r),
    };
  }

  [[nodiscard]]
  constexpr std::size_t index() const {
    const int f = std::to_underlying(m_file);
    const int r = std::to_underlying(m_rank);

    chess_assert(r < constants::BOARD_SIZE, "invalid rank {}", r);
    chess_assert(f < constants::BOARD_SIZE, "invalid file {}", f);

    return static_cast<std::size_t>(r) * constants::BOARD_SIZE + static_cast<std::size_t>(f);
  }

  [[nodiscard]]
  constexpr File file() const {
    return m_file;
  }

  [[nodiscard]]
  constexpr Rank rank() const {
    return m_rank;
  }

  constexpr bool operator==(this const Square &self, const Square &other) = default;

private:
  File m_file;
  Rank m_rank;
};
} // namespace chess
