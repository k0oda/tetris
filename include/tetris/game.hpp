#pragma once

#include "include/tetris/screen.hpp"

#include <cstdlib>

namespace tetris {

class Game {
public:
  static constexpr std::size_t default_height = 22;
  static constexpr std::size_t default_width = 22;

  Game(Screen *screen, std::size_t fh = default_height,
       std::size_t fw = default_width);

  Game(std::size_t sh, std::size_t sw, std::size_t fh = default_height,
       std::size_t fw = default_width);

  void main_loop();

private:
  Screen *screen_;

  unsigned min_x_, max_x_, min_y_, max_y_;
};

} // namespace tetris
