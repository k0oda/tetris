#include "include/tetris/screen.hpp"

#include <iostream>
#include <string>
#include <string_view>

using namespace tetris;

Screen::Screen(unsigned height, unsigned width)
    : height_(height), width_(width), buffer_(height * width, ' ') {
  frame_.reserve(height_ * (width_ + 1) + 4);
  std::cout << "\033[?1049h\033[?25l\033[H" << std::flush;
}

Screen::~Screen() { std::cout << "\033[?25h\033[?1049l" << std::flush; }

char &Screen::at(unsigned x, unsigned y) { return buffer_.at(y * width_ + x); }
char Screen::at(unsigned x, unsigned y) const {
  return buffer_.at(y * width_ + x);
}

char &Screen::operator[](unsigned idx) { return buffer_.at(idx); }
char Screen::operator[](unsigned idx) const { return buffer_.at(idx); }

unsigned Screen::height() { return height_; }

unsigned Screen::width() { return width_; }

void Screen::draw() {
  frame_ = "\033[H";

  std::string_view sv(buffer_.data(), buffer_.size());
  for (std::size_t row{}; row < buffer_.size(); row += width_) {
    frame_.append(sv.substr(row, width_));
    frame_.push_back('\n');
  }

  std::cout << frame_ << std::flush;
}
