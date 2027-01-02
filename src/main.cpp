#include <tetris/game.hpp>

#include <iostream>
#include <string>

int main() {
  unsigned score = 0;

  {
    tetris::Game game{};
    score = game.run();
  }

  const std::wstring text = L"Game end! Score: " + std::to_wstring(score);
  const std::wstring line(text.size() + 2, L'─');

  std::wcout << L"\n┌" << line << L"┐\n";
  std::wcout << L"│ " << text << L" │\n";
  std::wcout << L'└' << line << L'┘' << std::endl;

  return 0;
}
