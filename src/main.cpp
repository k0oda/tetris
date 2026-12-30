#include <include/tetris/game.hpp>
#include <include/tetris/screen.hpp>

using namespace tetris;

int main() {
  Screen screen{};
  Game game(&screen, 22, 22);

  game.main_loop();

  return 0;
}
