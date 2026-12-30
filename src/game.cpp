#include "include/tetris/game.hpp"

#include <chrono>
#include <thread>

using namespace tetris;

Game::Game(std::size_t fh, std::size_t fw)
    : Game(Screen::default_height, Screen::default_width, fh, fw) {}

Game::Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw)
    : screen_(sh, sw) {
  const unsigned x = screen_.width() / 2;
  const unsigned y = screen_.height() / 2;

  Figure border = Figure::make_box(fh, fw);
  screen_.place_figure(border, x, y);

  const unsigned half_fw = fw / 2;
  const unsigned half_fh = fh / 2;

  border_lt_x_ = x - half_fw;
  border_lt_y_ = y - half_fh;

  border_br_x_ = border_lt_x_ + fw - 1;
  border_br_y_ = border_lt_y_ + fh - 1;

  spawn_active();
}

void Game::main_loop() {
  screen_.place_figure(active_figure_, active_x_, active_y_);

  int vy = 1;

  const int cy = (border_lt_y_ + border_br_y_) / 2;

  while (true) {
    const int top_y = active_y_ - static_cast<int>(active_figure_.height() / 2);
    const int bottom_y = top_y + static_cast<int>(active_figure_.height()) - 1;

    if (bottom_y >= border_br_y_ - 1)
      vy = -1;
    else if (top_y <= border_lt_y_ + 1)
      vy = 1;

    if (active_y_ == cy)
      rotate_active();

    move_active(0, vy);

    screen_.draw();
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
  }
}

void Game::spawn_active() {
  active_figure_ = Figure::make_random_tetromino();

  const int inner_left_x = border_lt_x_ + 1;
  const int inner_width = border_br_x_ - border_lt_x_ - 1;

  active_x_ = inner_left_x + inner_width / 2;
  active_y_ = border_lt_y_ + 1 + active_figure_.height() / 2;
}

void Game::rotate_active() {
  screen_.place_figure(active_figure_.erased(), active_x_, active_y_);
  active_figure_.rotate();
  screen_.place_figure(active_figure_, active_x_, active_y_);
}

void Game::move_active(int vx, int vy) {
  screen_.place_figure(active_figure_.erased(), active_x_, active_y_);
  active_x_ += vx;
  active_y_ += vy;
  screen_.place_figure(active_figure_, active_x_, active_y_);
}
