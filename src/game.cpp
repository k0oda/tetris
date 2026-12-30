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

  top_border_x_ = x;
  top_border_y_ = y - fh / 2;

  spawn_active();
}

void Game::main_loop() {
  while (true) {
    screen_.place_figure(active_figure_, active_x_, active_y_);
    screen_.draw();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    Figure empty = active_figure_;
    empty.fill(L' ');
    screen_.place_figure(empty, active_x_, active_y_);
    screen_.draw();

    active_figure_.rotate();
  }
}

void Game::spawn_active() {
  active_x_ = top_border_x_;
  active_y_ = top_border_y_ + 2;

  active_figure_ = Figure::make_random_tetromino();
}
