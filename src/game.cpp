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
      if (!is_collided())
        move_active(0, 1);
      else {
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
    if (can_rotate_active())
      rotate_active();
    break;
  case Key::Down:
    if (!is_collided())
      move_active(0, 1);
    break;
  case Key::Left:
    if (can_move_active(-2))
      move_active(-2, 0);
    break;
  case Key::Right:
    if (can_move_active(2))
      move_active(2, 0);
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

bool Game::can_rotate_active() {
  Figure rotated = active_figure_.rotated();

  const int left_x = active_x_ - rotated.width() / 2;
  const int right_x = left_x + rotated.width() - 1;

  if (left_x <= border_left_x_ || right_x >= border_right_x_)
    return false;

  const int top_y = active_y_ - rotated.height() / 2;
  const int bottom_y = top_y + rotated.height() - 1;

  if (top_y <= border_top_y_ || bottom_y >= border_bottom_y_)
    return false;

  return true;
}

void Game::rotate_active() {
  screen_.place_figure(active_figure_.erased(), active_x_, active_y_);
  active_figure_.rotate();
  screen_.place_figure(active_figure_, active_x_, active_y_);
}

bool Game::can_move_active(int vx) {
  if (vx != 0) {
    const int left_x = (active_x_ + vx) - active_figure_.width() / 2;
    const int right_x = left_x + active_figure_.width() - 1;

    if (left_x <= border_left_x_ || right_x >= border_right_x_)
      return false;
  }

  return true;
}

bool Game::is_collided() {
  const int top_y = active_y_ - active_figure_.height() / 2;
  const int bottom_y = top_y + active_figure_.height();

  const int left_x = active_x_ - active_figure_.width() / 2;
  const int right_x = left_x + active_figure_.width() - 1;

  for (int x = left_x; x <= right_x; x++) {
    if (cell::is_significant(screen_.at(x, bottom_y)))
      return true;
  }

  return false;
}

void Game::move_active(int vx, int vy) {
  screen_.place_figure(active_figure_.erased(), active_x_, active_y_);
  active_x_ += vx;
  active_y_ += vy;
  screen_.place_figure(active_figure_, active_x_, active_y_);
}
