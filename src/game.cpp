#include "include/tetris/game.hpp"

#include <chrono>
#include <thread>

using namespace tetris;

Game::Game(std::size_t fh, std::size_t fw)
    : Game(Screen::default_height, Screen::default_width, fh, fw) {}

Game::Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw)
    : screen_(sh, sw), active_figure_(Figure::make_random_tetromino()) {
  unsigned x = screen_.width() / 2;
  unsigned y = screen_.height() / 2;

  Figure border = Figure::make_box(fh, fw);
  screen_.place_figure(border, x, y);
}

void Game::main_loop() {
  unsigned x = screen_.width() / 2;
  unsigned y = screen_.height() / 2;

  while (true) {
    screen_.place_figure(active_figure_, x, y);
    screen_.draw();
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    Figure empty = active_figure_;
    empty.fill(L' ');
    screen_.place_figure(empty, x, y);
    screen_.draw();

    active_figure_.rotate();
  }
}
