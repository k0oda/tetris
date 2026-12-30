#pragma once

#include "include/tetris/cell.hpp"

#include <cstddef>
#include <string_view>
#include <vector>

namespace tetris {

enum class TetrominoType { I, O, T, J, L, S, Z };

class Figure {
public:
  Figure() = default;

  Figure(std::size_t height, std::size_t width,
         wchar_t fill = cell::transparent);

  Figure(std::size_t height, std::size_t width, std::wstring_view buffer);

  static Figure make_box(std::size_t height, std::size_t width,
                         wchar_t fill = cell::transparent);

  static Figure make_tetromino(TetrominoType type);

  static Figure make_random_tetromino();

  wchar_t at(unsigned x, unsigned y) const;
  wchar_t &at(unsigned x, unsigned y);

  wchar_t operator[](unsigned idx) const;
  wchar_t &operator[](unsigned idx);

  std::size_t height() const;
  std::size_t width() const;

  void rotate();
  Figure rotated() const;

  void fill(const wchar_t ch);
  void fill_significant(const wchar_t ch);

  void clear();
  void clear_significant();
  Figure cleared() const;

  void erase();
  void erase_significant();
  Figure erased() const;

private:
  std::size_t height_ = 0, width_ = 0;

  std::vector<wchar_t> buffer_;
};

} // namespace tetris
