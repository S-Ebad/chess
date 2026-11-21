#pragma once

#include "board.hpp"
#include "engine/move.hpp"

namespace chess {
// Owns the game: the board and, later, the rules (legal moves, check, game over).
class Engine {
public:
  // Starts a new game from the standard starting position, White to move.
  Engine();

  // Returns the current board, read-only (e.g. for the renderer to draw).
  [[nodiscard]]
  const Board &board() const {
    return m_board;
  }

  // Plays a move on the board if it's allowed.
  // For now a move is allowed if `from` holds a piece of the side to move and
  // `to` doesn't hold one of that side's own pieces. Legal-move rules (how each
  // piece moves, check, castling, etc.) come later.
  //
  // Returns true if the move was played, or false (leaving the board unchanged) if it wasn't allowed.
  [[nodiscard]]
  bool make_move(const Move &move);

private:
  Board m_board;
};
} // namespace chess
