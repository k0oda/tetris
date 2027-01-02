#include <tetris/game.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdlib>
#include <format>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unistd.h>

using tetris::Game;

struct Options {
  Game::Difficulty difficulty = Game::Difficulty::EASY;
  std::size_t height = Game::default_height;
  std::size_t width = Game::default_width;
};

static void print_help(std::string_view program) {
  const bool styled = isatty(STDOUT_FILENO) && !std::getenv("NO_COLOR");

  const std::string_view header = styled ? "\033[1;4m" : "";
  const std::string_view bold = styled ? "\033[1m" : "";
  const std::string_view reset = styled ? "\033[0m" : "";

  const auto section = [&](std::string_view title) {
    std::cout << std::format("\n{}{}{}\n", header, title, reset);
  };

  const auto option = [&](std::string_view flags, std::string_view value,
                          std::string_view description) {
    constexpr std::size_t column = 28;
    std::cout << std::format("  {}{}{} {:<{}}{}\n", bold, flags, reset, value,
                             column - flags.size() - 1, description);
  };

  std::cout << std::format("Terminal Tetris\n\n{}Usage:{} {}{}{} [OPTIONS]\n",
                           header, reset, bold, program, reset);

  section("OPTIONS:");
  option("    --difficulty", "<LEVEL>",
         "game speed [default: easy] [possible values: easy, medium, hard]");
  option(
      "    --height", "<ROWS>",
      std::format("well height in cells [default: {}]", Game::default_height));
  option("    --width", "<COLS>",
         std::format("well width in cells [default: {}]", Game::default_width));
  option("-h, --help", "", "print help");

  section("CONTROLS:");
  option("Left, Right", "", "move");
  option("Up", "", "rotate");
  option("Down", "", "soft drop");
  option("Space", "", "hard drop");
  option("q, Esc", "", "exit");
}

static bool wants_help(std::span<char *> args) {
  return std::ranges::any_of(args, [](std::string_view arg) {
    return arg == "--help" || arg == "-h";
  });
}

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

    if (wants_help(args.subspan(1))) {
      print_help(args[0]);
      return 0;
    }

    options = parse_options(args.subspan(1));

    Game game{options.height, options.width, options.difficulty};
    score = game.run();
  } catch (const std::exception &error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  const std::array<std::wstring, 4> lines{
      L"Game end", L"", std::format(L"Score: {}", score),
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
