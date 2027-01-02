#pragma once

#include "include/tetris/figure.hpp"
#include "include/tetris/input.hpp"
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
  void init(std::size_t fh, std::size_t fw);

  void handle_input(const InputEvent &event);

  void spawn_active();

  bool can_rotate_active();
  void rotate_active();

  bool can_move_active(int vx);
  void move_active(int vx, int vy);

  bool is_collided();

  Screen screen_;
  Input input_;

  bool is_running_ = true;

  int border_left_x_ = 0, border_right_x_ = 0;
  int border_top_y_ = 0, border_bottom_y_ = 0;

  Figure active_figure_;
  int active_x_ = 0, active_y_ = 0;
};

} // namespace tetris
