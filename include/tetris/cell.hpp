#pragma once

namespace tetris::cell {

inline constexpr wchar_t transparent = L'\0';
inline constexpr wchar_t empty = L' ';

inline constexpr int width = 2;
inline constexpr int height = 1;

constexpr bool is_blank(const wchar_t ch) noexcept {
  return ch == transparent || ch == empty;
}

constexpr bool is_significant(const wchar_t ch) noexcept {
  return !is_blank(ch);
}

constexpr int half_aligned(int diff) { return diff / 2 / width * width; }

} // namespace tetris::cell
