#pragma once

#include "include/tetris/figure.hpp"
#include "include/tetris/screen.hpp"

#include <cstddef>

namespace tetris {

class Game {
public:
  static constexpr std::size_t default_height = 22;
  static constexpr std::size_t default_width = 22;

  Game(std::size_t fh = default_height, std::size_t fw = default_width);

  Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw);

  void main_loop();

private:
  void spawn_active();
  void rotate_active();
  void move_active(int vector_x, int vector_y);

  Screen screen_;

  int border_lt_x_ = 0, border_lt_y_ = 0;
  int border_br_x_ = 0, border_br_y_ = 0;

  Figure active_figure_;
  int active_x_ = 0, active_y_ = 0;
};

} // namespace tetris
