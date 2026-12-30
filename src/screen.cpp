#include "include/tetris/screen.hpp"
#include "include/tetris/cell.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>

using namespace tetris;

Screen::Screen(std::size_t height, std::size_t width)
    : height_(height), width_(width), buffer_(height * width, cell::empty) {
  frame_.reserve(height_ * (width_ + 1) +
                 4); // +1 for each \n and +4 for caret 1:1 pos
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

wchar_t Screen::operator[](unsigned idx) const { return buffer_.at(idx); }

wchar_t &Screen::operator[](unsigned idx) { return buffer_.at(idx); }

std::size_t Screen::height() { return height_; }

std::size_t Screen::width() { return width_; }

void Screen::place_figure(const Figure &figure, unsigned x, unsigned y) {
  const unsigned min_x = x - figure.width() / 2;
  const unsigned min_y = y - figure.height() / 2;

  for (std::size_t fy = 0; fy < figure.height(); fy++) {
    const unsigned sy = min_y + fy;

    for (std::size_t fx = 0; fx < figure.width(); fx++) {
      const unsigned sx = min_x + fx;

      wchar_t ch = figure.at(fx, fy);
      if (ch != cell::transparent)
        at(sx, sy) = ch;
    }
  }
}

void Screen::draw() {
  frame_ = L"\033[H";

  const std::wstring_view sv(buffer_.data(), buffer_.size());
  for (std::size_t row{}; row < buffer_.size(); row += width_) {
    frame_.append(sv.substr(row, width_));
    frame_.push_back(L'\n');
  }

  std::wcout << frame_ << std::flush;
}

void Screen::fill(const wchar_t ch) { std::ranges::fill(buffer_, ch); }

void Screen::clear() { std::ranges::fill(buffer_, cell::empty); }
