#include <include/tetris/game.hpp>
#include <include/tetris/screen.hpp>

using namespace tetris;

int main() {
  Game game{};

  game.main_loop();

  return 0;
}
