#pragma once

#include "tetris/figure.hpp"
#include "tetris/input.hpp"
#include "tetris/screen.hpp"

#include <cstddef>

namespace tetris {

class Game {
public:
  static constexpr std::size_t default_height = 20;
  static constexpr std::size_t default_width = 10;

  enum class Difficulty { EASY, MEDIUM, HARD };

  static constexpr std::wstring_view difficulty_name(Difficulty difficulty) {
    switch (difficulty) {
    case Difficulty::EASY:
      return L"Easy";
    case Difficulty::MEDIUM:
      return L"Medium";
    case Difficulty::HARD:
      return L"Hard";
    }
    return L"Unknown";
  }

  Game(Difficulty difficulty);

  Game(std::size_t fh = default_height, std::size_t fw = default_width,
       Difficulty difficulty = Difficulty::EASY);

  Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw,
       Difficulty difficulty);

  unsigned run();

private:
  void init(std::size_t rows, std::size_t cols);

  bool try_spawn();
  void lock();
  unsigned clear_lines();

  void handle_input(const InputEvent &event);
  void soft_drop();
  void hard_drop();

  bool can_fall();
  bool try_move(int vx, int vy);
  bool try_rotate();

  void add_score(unsigned value);
  void draw_score();

  Screen screen_;
  Input input_;

  bool is_running_ = true;

  int border_left_x_ = 0, border_right_x_ = 0;
  int border_top_y_ = 0, border_bottom_y_ = 0;

  Figure active_;
  int active_x_ = 0, active_y_ = 0;

  unsigned score_ = 0;
  Difficulty difficulty_;
};

} // namespace tetris
