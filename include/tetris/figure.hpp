#pragma once

#include <cstdlib>
#include <vector>

namespace tetris {

constexpr wchar_t top_left_border = L'┏';
constexpr wchar_t top_right_border = L'┓';

constexpr wchar_t bottom_left_border = L'┗';
constexpr wchar_t bottom_right_border = L'┛';

constexpr wchar_t vertical_border = L'┃';
constexpr wchar_t horizontal_border = L'━';

enum class TetrominoType { I, O, T, J, L, S, Z };

class Figure {
public:
  Figure(std::size_t height, std::size_t width, unsigned x, unsigned y,
         wchar_t fill = L'\0');

  static Figure make_box(std::size_t height, std::size_t width, unsigned x,
                         unsigned y, wchar_t fill = L'\0');

  static Figure make_tetromino(TetrominoType type, int x, int y);

  wchar_t at(unsigned x, unsigned y) const;
  wchar_t &at(unsigned x, unsigned y);

  wchar_t operator[](unsigned idx) const;
  wchar_t &operator[](unsigned idx);

  std::size_t height() const;
  std::size_t width() const;

  unsigned x() const;
  unsigned y() const;

  void fill(const wchar_t ch);

private:
  std::size_t height_, width_;
  unsigned x_, y_;

  std::vector<wchar_t> buffer_;
};

} // namespace tetris
