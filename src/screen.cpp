#include "include/tetris/screen.hpp"
#include "include/tetris/cell.hpp"

#include <algorithm>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>

using namespace tetris;

static std::pair<std::size_t, std::size_t> terminal_size() {
  winsize size;
  if (ioctl(STDIN_FILENO, TIOCGWINSZ, &size) < 0 || size.ws_row == 0 ||
      size.ws_col == 0) {
    return {Screen::default_height, Screen::default_width};
  }
  return {size.ws_row, size.ws_col};
}

Screen::Screen() : Screen(terminal_size()) {}

Screen::Screen(std::pair<std::size_t, std::size_t> size)
    : Screen(size.first, size.second) {}

Screen::Screen(std::size_t height, std::size_t width)
    : height_(height), width_(width), buffer_(height * width, cell::empty) {
  frame_.reserve(height_ * (width_ + 1) +
                 3); // +1 for each \n and +3 for caret 1:1 pos
  std::locale::global(std::locale(""));
  std::wcout.imbue(std::locale());
  std::wcout << L"\033[?1049h\033[?25l\033[H" << std::flush;
}

Screen::~Screen() { std::wcout << L"\033[?25h\033[?1049l" << std::flush; }

wchar_t Screen::at(unsigned x, unsigned y) const {
  return buffer_.at(y * width_ + x);
}

wchar_t &Screen::at(unsigned x, unsigned y) {
  return buffer_.at(y * width_ + x);
}

wchar_t Screen::operator[](unsigned idx) const { return buffer_[idx]; }

wchar_t &Screen::operator[](unsigned idx) { return buffer_[idx]; }

std::size_t Screen::height() const { return height_; }

std::size_t Screen::width() const { return width_; }

bool Screen::can_place_figure(const Figure &figure, int x, int y) {
  const int width = static_cast<int>(figure.width());
  const int height = static_cast<int>(figure.height());

  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      if (cell::is_significant(figure.at(col, row)) &&
          cell::is_significant(at(x + col, y + row)))
        return false;
    }
  }

  return true;
}

void Screen::place_figure(const Figure &figure, int x, int y) {
  const int fig_w = static_cast<int>(figure.width());
  const int fig_h = static_cast<int>(figure.height());

  const int scr_w = static_cast<int>(width_);
  const int scr_h = static_cast<int>(height_);

  for (int fy = 0; fy < fig_h; fy++) {
    const int sy = y + fy;
    if (sy < 0 || sy >= scr_h)
      continue;

    for (int fx = 0; fx < fig_w; fx++) {
      const int sx = x + fx;
      if (sx < 0 || sx >= scr_w)
        continue;

      const wchar_t ch = figure.at(fx, fy);
      if (ch != cell::transparent)
        at(sx, sy) = ch;
    }
  }
}

void Screen::place_text(std::wstring_view text, int x, int y) {
  const int scr_w = static_cast<int>(width_);
  const int scr_h = static_cast<int>(height_);

  if (y < 0 || y >= scr_h)
    return;

  for (std::size_t i = 0; i < text.size(); i++) {
    const int sx = x + i;
    if (sx < 0 || sx >= scr_w)
      continue;

    at(sx, y) = text[i];
  }
}

void Screen::render() {
  frame_ = L"\033[H";

  const std::wstring_view sv(buffer_.data(), buffer_.size());
  const std::size_t last_row = buffer_.size() - width_;

  for (std::size_t row{}; row < last_row; row += width_) {
    frame_.append(sv.substr(row, width_));
    frame_.push_back(L'\n');
  }

  frame_.append(sv.substr(last_row, width_));

  std::wcout.write(frame_.data(), frame_.size());
  std::wcout.flush();
}

void Screen::fill(const wchar_t ch) { std::ranges::fill(buffer_, ch); }

void Screen::clear() { std::ranges::fill(buffer_, cell::empty); }
