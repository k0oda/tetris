#include "include/tetris/game.hpp"
#include "include/tetris/figure.hpp"

#include <chrono>
#include <thread>

using namespace tetris;

Game::Game(std::size_t fh, std::size_t fw) {
  unsigned x = screen_.width() / 2;
  unsigned y = screen_.height() / 2;

  Figure border = Figure::make_box(fh, fw);
  screen_.place_figure(border, x, y);
}

Game::Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw)
    : screen_(sh, sw) {
  unsigned x = screen_.width() / 2;
  unsigned y = screen_.height() / 2;

  Figure border = Figure::make_box(fh, fw);
  screen_.place_figure(border, x, y);
}

void Game::main_loop() {
  unsigned x = screen_.width() / 2;
  unsigned y = screen_.height() / 2;

  while (true) {
    for (int i = 0; i <= static_cast<int>(TetrominoType::Z); i++) {
      auto tetr = Figure::make_tetromino(static_cast<TetrominoType>(i));
      screen_.place_figure(tetr, x, y);
      screen_.draw();
      std::this_thread::sleep_for(std::chrono::milliseconds(500));

      tetr.fill(L' ');
      screen_.place_figure(tetr, x, y);
      screen_.draw();

      tetr = Figure::make_tetromino(static_cast<TetrominoType>(i));
      tetr.rotate();
      screen_.place_figure(tetr, x, y);
      screen_.draw();
      std::this_thread::sleep_for(std::chrono::milliseconds(500));

      tetr.fill(L' ');
      screen_.place_figure(tetr, x, y);
      screen_.draw();
    }
  }
}
