#include <tetris/game.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <format>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>

using tetris::Game;

struct Options {
  Game::Difficulty difficulty = Game::Difficulty::EASY;
  std::size_t height = Game::default_height;
  std::size_t width = Game::default_width;
};

static Game::Difficulty parse_difficulty(std::string_view arg) {
  if (arg == "easy")
    return Game::Difficulty::EASY;
  if (arg == "medium")
    return Game::Difficulty::MEDIUM;
  if (arg == "hard")
    return Game::Difficulty::HARD;
  throw std::invalid_argument(std::format("unknown difficulty: {}", arg));
}

static std::size_t parse_size(std::string_view arg) {
  std::size_t value = 0;
  const char *end = arg.data() + arg.size();
  const auto [ptr, error] = std::from_chars(arg.data(), end, value);

  if (error != std::errc{} || ptr != end || value < 4 || value > 100)
    throw std::invalid_argument(
        std::format("size must be a number from 4 to 100, got: {}", arg));

  return value;
}

static Options parse_options(std::span<char *> args) {
  Options options;

  for (std::size_t i = 0; i < args.size(); i += 2) {
    const std::string_view name = args[i];

    if (i + 1 >= args.size())
      throw std::invalid_argument(std::format("missing value for {}", name));

    const std::string_view value = args[i + 1];

    if (name == "--difficulty")
      options.difficulty = parse_difficulty(value);
    else if (name == "--height")
      options.height = parse_size(value);
    else if (name == "--width")
      options.width = parse_size(value);
    else
      throw std::invalid_argument(std::format("unknown option: {}", name));
  }

  return options;
}

int main(int argc, char *argv[]) {
  Options options;
  unsigned score = 0;

  try {
    const std::span args(argv, static_cast<std::size_t>(argc));
    options = parse_options(args.subspan(1));

    Game game{options.height, options.width, options.difficulty};
    score = game.run();
  } catch (const std::exception &error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  const std::array<std::wstring, 3> lines{
      L"Game end!", std::format(L"Score: {}", score),
      std::format(L"Difficulty: {}",
                  Game::difficulty_name(options.difficulty))};

  std::size_t width = 0;
  for (const auto &line : lines)
    width = std::max(width, line.size());

  std::wcout << std::format(L"\n┌{:─<{}}┐\n", L"", width + 2);

  for (const auto &line : lines)
    std::wcout << std::format(L"│ {:^{}} │\n", line, width);

  std::wcout << std::format(L"└{:─<{}}┘", L"", width + 2) << std::endl;

  return 0;
}
