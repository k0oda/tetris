#include "include/tetris/figure.hpp"
#include "tetris/cell.hpp"

#include <algorithm>
#include <array>
#include <random>
#include <stdexcept>
#include <utility>

using namespace tetris;
using namespace std::literals;

struct TetrominoTemplate {
  std::size_t height;
  std::size_t width;
  std::wstring_view data;
};

constexpr std::array<TetrominoTemplate, 7> tetromino_templates{{
    // clang-format off
    // I
    {1, 8, L"[][][][]"sv},

    // O
    {2, 4,
      L"[][]"
            L"[][]"sv},

    // T
    {2, 6,
      L"[][][]"
          L"\0\0[]\0\0"sv},

    // J
    {3, 4,
      L"\0\0[]"
            L"\0\0[]"
              L"[][]"sv},

    // L
    {3, 4,
      L"[]\0\0"
            L"[]\0\0"
            L"[][]"sv},

    // S
    {2, 6,
      L"\0\0[][]"
              L"[][]\0\0"sv},

    // Z
    {2, 6,
      L"[][]\0\0"
          L"\0\0[][]"sv},
    // clang-format on
}};

constexpr wchar_t top_left_border = L'┏';
constexpr wchar_t top_right_border = L'┓';

constexpr wchar_t bottom_left_border = L'┗';
constexpr wchar_t bottom_right_border = L'┛';

constexpr wchar_t vertical_border = L'┃';
constexpr wchar_t horizontal_border = L'━';

Figure::Figure(std::size_t height, std::size_t width, wchar_t fill)
    : height_{height}, width_{width}, buffer_(height_ * width_, fill) {}

Figure::Figure(std::size_t height, std::size_t width, std::wstring_view buffer)
    : height_{height}, width_{width}, buffer_(buffer.begin(), buffer.end()) {}

Figure Figure::make_box(std::size_t height, std::size_t width, wchar_t fill) {
  if (height < 2 || width < 2)
    throw std::invalid_argument("Height and width must be at least 2");

  Figure figure(height, width, fill);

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

Figure Figure::make_tetromino(TetrominoType type) {
  const TetrominoTemplate &tmpl =
      tetromino_templates[static_cast<size_t>(type)];
  return Figure(tmpl.height, tmpl.width, tmpl.data);
}

Figure Figure::make_random_tetromino() {
  static std::mt19937 rng{std::random_device{}()};
  static std::uniform_int_distribution<unsigned> dist(
      0, static_cast<unsigned>(TetrominoType::Z));

  return make_tetromino(static_cast<TetrominoType>(dist(rng)));
}

wchar_t Figure::at(unsigned x, unsigned y) const {
  return buffer_.at(y * width_ + x);
}

wchar_t &Figure::at(unsigned x, unsigned y) {
  return buffer_.at(y * width_ + x);
}

wchar_t Figure::operator[](unsigned idx) const { return buffer_[idx]; }

wchar_t &Figure::operator[](unsigned int idx) { return buffer_[idx]; }

std::size_t Figure::height() const { return height_; }

std::size_t Figure::width() const { return width_; }

void Figure::rotate() {
  const std::size_t logical_w =
      width_ / 2; // We use 2 chars for one cell for terminal proportions
  const std::size_t logical_h = height_;

  const std::size_t new_h = logical_w;
  const std::size_t new_w = logical_h * 2;

  std::vector<wchar_t> rotated(new_h * new_w, cell::transparent);

  for (unsigned cy = 0; cy < logical_h; cy++) {
    for (unsigned cx = 0; cx < logical_w; cx++) {
      const unsigned new_cx = logical_h - 1 - cy;
      const unsigned new_cy = cx;

      const std::size_t old_idx = cy * width_ + cx * 2;
      const std::size_t new_idx = new_cy * new_w + new_cx * 2;

      rotated[new_idx] = buffer_[old_idx];
      rotated[new_idx + 1] = buffer_[old_idx + 1];
    }
  }

  height_ = new_h;
  width_ = new_w;
  buffer_ = std::move(rotated);
}

Figure Figure::rotated() const {
  Figure copy = *this;
  copy.rotate();
  return copy;
}

void Figure::fill(const wchar_t ch) { std::ranges::fill(buffer_, ch); }

void Figure::fill_significant(const wchar_t ch) {
  std::ranges::replace_if(buffer_, cell::is_significant, ch);
}

void Figure::clear() { fill(cell::transparent); }

void Figure::clear_significant() { fill_significant(cell::transparent); }

Figure Figure::cleared() const {
  Figure copy = *this;
  copy.clear_significant();
  return copy;
}

void Figure::erase() { fill(cell::empty); }

void Figure::erase_significant() { fill_significant(cell::empty); }

Figure Figure::erased() const {
  Figure copy = *this;
  copy.erase_significant();
  return copy;
}
