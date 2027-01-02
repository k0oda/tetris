#include "tetris/game.hpp"
#include "tetris/cell.hpp"

#include <array>
#include <chrono>
#include <stdexcept>
#include <string>

using namespace tetris;
using namespace std::chrono_literals;

static constexpr std::array<unsigned, 5> points{0, 100, 300, 500, 800};

Game::Game(Difficulty difficulty)
    : Game(default_height, default_width, difficulty) {}

Game::Game(std::size_t fh, std::size_t fw, Difficulty difficulty)
    : screen_(), difficulty_(difficulty) {
  init(fh, fw);
}

Game::Game(std::size_t sh, std::size_t sw, std::size_t fh, std::size_t fw,
           Difficulty difficulty)
    : screen_(sh, sw), difficulty_(difficulty) {
  init(fh, fw);
}

void Game::init(std::size_t rows, std::size_t cols) {
  const std::size_t fh = rows + 2;
  const std::size_t fw = cols * cell::width + 2;

  if (fh > screen_.height() || fw > screen_.width())
    throw std::invalid_argument(
        "field dimensions are bigger than screen dimensions");

  border_left_x_ = (screen_.width() - fw) / 2;
  border_right_x_ = border_left_x_ + fw - 1;

  border_top_y_ = (screen_.height() - fh) / 2;
  border_bottom_y_ = border_top_y_ + fh - 1;

  screen_.place_figure(Figure::make_box(fh, fw), border_left_x_, border_top_y_);
  draw_score();
}

unsigned Game::run() {
  using clock = std::chrono::steady_clock;

  try_spawn();
  screen_.render();

  const auto drop_interval = [&] {
    switch (difficulty_) {
    case Difficulty::EASY:
      return 500ms;
    case Difficulty::MEDIUM:
      return 300ms;
    case Difficulty::HARD:
      return 150ms;
    }
    return 500ms;
  }();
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

    if (is_running_ && clock::now() >= next_drop) {
      if (!try_move(0, cell::height) || !can_fall())
        lock();

      next_drop += drop_interval;

      if (next_drop <= clock::now()) {
        next_drop = clock::now() + drop_interval;
      }

      screen_.render();
    }
  }

  return score_;
}

bool Game::try_spawn() {
  active_ = Figure::make_random_tetromino();

  const int inner_width = border_right_x_ - border_left_x_ - 1;
  const int free_width = inner_width - static_cast<int>(active_.width());

  const int new_x = border_left_x_ + 1 + cell::half_aligned(free_width);
  const int new_y = border_top_y_ + 1;

  const bool ok = screen_.can_place_figure(active_, new_x, new_y);
  if (ok) {
    active_x_ = new_x;
    active_y_ = new_y;
    screen_.place_figure(active_, active_x_, active_y_);
  }

  return ok;
}

void Game::lock() {
  add_score(points[clear_lines()]);

  if (!try_spawn())
    is_running_ = false;
}

unsigned Game::clear_lines() {
  const int left = border_left_x_ + 1;
  const int right = border_right_x_;

  const int top = border_top_y_ + 1;
  const int bottom = border_bottom_y_ - 1;

  int dst = bottom;

  unsigned cleared = 0;

  for (int src = bottom; src >= top; src--) {
    bool is_full = true;
    for (int col = left; col < right; col++) {
      if (!cell::is_significant(screen_.at(col, src))) {
        is_full = false;
        break;
      }
    }

    if (is_full) {
      cleared++;
      continue;
    }

    if (dst != src) {
      for (int col = left; col < right; col++)
        screen_.at(col, dst) = screen_.at(col, src);
    }
    dst--;
  }

  for (; dst >= top; dst--) {
    for (int col = left; col < right; col++)
      screen_.at(col, dst) = cell::empty;
  }

  return cleared;
}

void Game::handle_input(const InputEvent &event) {
  switch (event.key) {
  case Key::Up:
    try_rotate();
    break;
  case Key::Left:
    try_move(-cell::width, 0);
    break;
  case Key::Right:
    try_move(cell::width, 0);
    break;
  case Key::Down:
    soft_drop();
    break;
  case Key::Space:
    hard_drop();
    break;
  case Key::Escape:
  case Key::Quit:
    is_running_ = false;
    break;
  default:
    break;
  }
}

void Game::soft_drop() {
  if (try_move(0, cell::height))
    add_score(1);
}

void Game::hard_drop() {
  unsigned distance = 0;
  while (try_move(0, cell::height))
    distance++;

  add_score(distance * 2);
  lock();
}

bool Game::can_fall() {
  screen_.place_figure(active_.erased(), active_x_, active_y_);

  const bool ok =
      screen_.can_place_figure(active_, active_x_, active_y_ + cell::height);

  screen_.place_figure(active_, active_x_, active_y_);
  return ok;
}

bool Game::try_move(int vx, int vy) {
  screen_.place_figure(active_.erased(), active_x_, active_y_);

  const bool ok =
      screen_.can_place_figure(active_, active_x_ + vx, active_y_ + vy);
  if (ok) {
    active_x_ += vx;
    active_y_ += vy;
  }

  screen_.place_figure(active_, active_x_, active_y_);
  return ok;
}

bool Game::try_rotate() {
  screen_.place_figure(active_.erased(), active_x_, active_y_);

  Figure rotated = active_.rotated();

  const int dw =
      static_cast<int>(active_.width()) - static_cast<int>(rotated.width());
  const int dh =
      static_cast<int>(active_.height()) - static_cast<int>(rotated.height());

  const int new_x = active_x_ + cell::half_aligned(dw);
  const int new_y = active_y_ + dh / 2;

  const bool ok = screen_.can_place_figure(rotated, new_x, new_y);
  if (ok) {
    active_ = std::move(rotated);
    active_x_ = new_x;
    active_y_ = new_y;
  }

  screen_.place_figure(active_, active_x_, active_y_);
  return ok;
}

void Game::add_score(unsigned value) {
  score_ += value;
  draw_score();
}

void Game::draw_score() {
  const std::wstring text = L"Score: " + std::to_wstring(score_);
  const int y = static_cast<int>(border_top_y_) - 1;
  const int x = static_cast<int>(border_left_x_);

  screen_.place_text(text, x, y);
}
