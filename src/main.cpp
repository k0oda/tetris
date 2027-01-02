#include <tetris/game.hpp>

#include <algorithm>
#include <array>
#include <format>
#include <iostream>
#include <string>

using tetris::Game;

int main() {
  unsigned score = 0;
  Game::Difficulty difficulty = Game::Difficulty::EASY;

  {
    Game game{};
    score = game.run();
  }

  const std::array<std::wstring, 3> lines{
      L"Game end!", std::format(L"Score: {}", score),
      std::format(L"Difficulty: {}", Game::difficulty_name(difficulty))};

  std::size_t width = 0;
  for (const auto &line : lines)
    width = std::max(width, line.size());

  std::wcout << std::format(L"\n┌{:─<{}}┐\n", L"", width + 2);

  for (const auto &line : lines)
    std::wcout << std::format(L"│ {:^{}} │\n", line, width);

  std::wcout << std::format(L"└{:─<{}}┘", L"", width + 2) << std::endl;

  return 0;
}
