#pragma once

namespace tetris::cell {

inline constexpr wchar_t transparent = L'\0';
inline constexpr wchar_t empty = L' ';

constexpr bool is_blank(const wchar_t ch) noexcept {
  return ch == transparent || ch == empty;
}

constexpr bool is_significant(const wchar_t ch) noexcept {
  return !is_blank(ch);
}

} // namespace tetris::cell
