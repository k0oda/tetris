#include "include/tetris/figure.hpp"

#include <algorithm>
#include <array>

using namespace tetris;
using namespace std::literals;

struct TetrominoTemplate {
  std::size_t height;
  std::size_t width;
  std::wstring_view data;
};

constexpr std::array<TetrominoTemplate, 7> tetromino_templates{{
    // I
    {1, 8, L"████████"sv},

    // O
    {2, 4,
     L"████"
     L"████"sv},

    // T
    {2, 6,
     L"██████"
     L"\0\0██\0\0"sv},

    // J
    {3, 4,
     L"\0\0██"
     L"\0\0██"
     L"████"sv},

    // L
    {3, 4,
     L"██\0\0"
     L"██\0\0"
     L"████"sv},

    // S
    {2, 6,
     L"\0\0████"
     L"████\0\0"sv},

    // Z
    {2, 6,
     L"████\0\0"
     L"\0\0████"sv},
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

void Figure::fill(const wchar_t ch) {
  for (unsigned y = 0; y < height_; y++) {
    for (unsigned x = 0; x < width_; x++) {
      at(x, y) = ch;
    }
  }
}

void Figure::clear() { std::ranges::fill(buffer_, L'\0'); }
