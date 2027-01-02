#pragma once

#include "include/tetris/figure.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace tetris {

class Screen {
public:
  static constexpr std::size_t default_height = 24;
  static constexpr std::size_t default_width = 80;

  Screen();

  Screen(std::size_t height, std::size_t width);

  Screen(const Screen &other) = delete;
  Screen &operator=(const Screen &other) = delete;

  Screen(Screen &&other) = delete;
  Screen &operator=(Screen &&other) = delete;

  ~Screen();

  wchar_t at(unsigned x, unsigned y) const;
  wchar_t &at(unsigned x, unsigned y);

  wchar_t operator[](unsigned idx) const;
  wchar_t &operator[](unsigned idx);

  std::size_t height() const;
  std::size_t width() const;

  bool can_place_figure(const Figure &figure, int x, int y);
  void place_figure(const Figure &figure, int x, int y);

  void place_text(std::wstring_view text, int x, int y);

  void render();

  void fill(const wchar_t ch);

  void clear();

private:
  explicit Screen(std::pair<std::size_t, std::size_t> size);

  std::size_t height_;
  std::size_t width_;

  std::vector<wchar_t> buffer_; // Modifiable buffer
  std::wstring frame_;          // Preallocated on constructor for atomic string
                                // construction in draw
};

} // namespace tetris
