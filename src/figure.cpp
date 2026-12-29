#include "include/tetris/figure.hpp"

using namespace tetris;

Figure::Figure(std::size_t height, std::size_t width, unsigned x, unsigned y,
               wchar_t fill)
    : height_{height}, width_{width}, x_{x}, y_{y},
      buffer_(height_ * width_, fill) {}

Figure Figure::make_box(std::size_t height, std::size_t width, unsigned int x,
                        unsigned int y, wchar_t fill) {
  Figure figure(height, width, x, y, fill);

  figure.at(0, 0) = top_left_border;
  figure.at(width - 1, 0) = top_right_border;

  figure.at(0, height - 1) = bottom_left_border;
  figure.at(width - 1, height - 1) = bottom_right_border;

  for (unsigned i = 1; i < width - 1; i++) {
    figure.at(i, 0) = horizontal_border;
    figure.at(i, height - 1) = horizontal_border;
  }

  for (unsigned i = 1; i < height - 1; i++) {
    figure.at(0, i) = vertical_border;
    figure.at(width - 1, i) = vertical_border;
  }

  return figure;
}

Figure Figure::make_tetromino(TetrominoType type, int x, int y) {}

wchar_t Figure::at(unsigned x, unsigned y) const {
  return buffer_.at(y * width_ + x);
}

wchar_t &Figure::at(unsigned x, unsigned y) {
  return buffer_.at(y * width_ + x);
}

wchar_t Figure::operator[](unsigned idx) const { return buffer_.at(idx); }

wchar_t &Figure::operator[](unsigned int idx) { return buffer_.at(idx); }

std::size_t Figure::height() const { return height_; }

std::size_t Figure::width() const { return width_; }

unsigned Figure::x() const { return x_; }

unsigned Figure::y() const { return y_; }

void Figure::fill(const wchar_t ch) {
  for (unsigned y = 0; y < height_; y++) {
    for (unsigned x = 0; x < width_; x++) {
      at(x, y) = ch;
    }
  }
}
