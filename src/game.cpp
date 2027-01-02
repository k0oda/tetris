#include "include/tetris/game.hpp"
#include "include/tetris/cell.hpp"

#include <chrono>
#include <stdexcept>

using namespace tetris;
using namespace std::chrono_literals;

Game::Game(std::size_t fh, std::size_t fw) : screen_() { init(fh, fw); }

Game::Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw)
    : screen_(sh, sw) {
  init(fh, fw);
}

void Game::init(std::size_t fh, std::size_t fw) {
  if (fh > screen_.height() || fw > screen_.width())
    throw std::runtime_error(
        "field dimensions are bigger than screen dimensions");

  const unsigned x = screen_.width() / 2;
  const unsigned y = screen_.height() / 2;

  Figure border = Figure::make_box(fh, fw);
  screen_.place_figure(border, x, y);

  const unsigned half_fw = fw / 2;
  const unsigned half_fh = fh / 2;

  border_left_x_ = x - half_fw;
  border_right_x_ = border_left_x_ + fw - 1;

  border_top_y_ = y - half_fh;
  border_bottom_y_ = border_top_y_ + fh - 1;

  spawn_active();
}

void Game::main_loop() {
  using clock = std::chrono::steady_clock;

  screen_.place_figure(active_figure_, active_x_, active_y_);
  screen_.render();

  auto drop_interval = 500ms;
  auto next_drop = clock::now() + drop_interval;

  while (is_running_) {
    const auto now = clock::now();

    int timeout_ms = 0;
    if (next_drop > now) {
      auto remaining =
          std::chrono::ceil<std::chrono::milliseconds>(next_drop - now);
      timeout_ms = static_cast<int>(remaining.count());
    }

    if (const auto event = input_.read(timeout_ms)) {
      handle_input(*event);
      screen_.render();
    }

    if (clock::now() >= next_drop) {
      if (!try_move(0, 1)) {
        spawn_active();
        screen_.place_figure(active_figure_, active_x_, active_y_);
      }

      next_drop += drop_interval;

      if (next_drop <= clock::now()) {
        next_drop = clock::now() + drop_interval;
      }

      screen_.render();
    }
  }
}

void Game::handle_input(const InputEvent &event) {
  switch (event.key) {
  case Key::Up:
    try_rotate();
    break;
  case Key::Down:
    try_move(0, 1);
    break;
  case Key::Left:
    try_move(-2, 0);
    break;
  case Key::Right:
    try_move(2, 0);
    break;
  case Key::Escape:
  case Key::Quit:
    is_running_ = false;
    break;
  default:
    break;
  }
}

void Game::spawn_active() {
  active_figure_ = Figure::make_random_tetromino();

  const int inner_left_x = border_left_x_ + 1;
  const int inner_width = border_right_x_ - border_left_x_ - 1;

  active_x_ = inner_left_x + inner_width / 2;
  active_y_ = border_top_y_ + 1 + active_figure_.height() / 2;
}

bool Game::can_place(const Figure &figure, int x, int y) {
  const int width = static_cast<int>(figure.width());
  const int height = static_cast<int>(figure.height());

  const int left_x = x - width / 2;
  const int top_y = y - height / 2;

  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      if (!cell::is_significant(figure.at(col, row)))
        continue;

      const int sx = left_x + col;
      const int sy = top_y + row;

      if (cell::is_significant(screen_.at(sx, sy)))
        return false;
    }
  }

  return true;
}

bool Game::try_rotate() {
  screen_.place_figure(active_figure_.erased(), active_x_, active_y_);

  Figure rotated = active_figure_.rotated();
  const bool ok = can_place(rotated, active_x_, active_y_);
  if (ok)
    active_figure_ = std::move(rotated);

  screen_.place_figure(active_figure_, active_x_, active_y_);
  return ok;
}

bool Game::try_move(int vx, int vy) {
  screen_.place_figure(active_figure_.erased(), active_x_, active_y_);

  const bool ok = can_place(active_figure_, active_x_ + vx, active_y_ + vy);
  if (ok) {
    active_x_ += vx;
    active_y_ += vy;
  }

  screen_.place_figure(active_figure_, active_x_, active_y_);
  return ok;
}
