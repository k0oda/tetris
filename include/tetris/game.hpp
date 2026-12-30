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

  void spawn_active();

private:
  Screen screen_;

  Figure active_figure_;
  int active_x_, active_y_;
};

} // namespace tetris
