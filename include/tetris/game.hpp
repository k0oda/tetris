#pragma once

#include "include/tetris/screen.hpp"

#include <cstdlib>

namespace tetris {

constexpr std::size_t default_field_height = 20;
constexpr std::size_t default_field_width = 10;

class Game {
public:
  Game(Screen *screen, std::size_t fh = default_field_height,
       std::size_t fw = default_field_width);

  Game(std::size_t sh, std::size_t sw, std::size_t fh = default_field_height,
       std::size_t fw = default_field_width);

  void main_loop();

private:
  Screen *screen_;

  unsigned min_x_, max_x_, min_y_, max_y_;
};

} // namespace tetris
