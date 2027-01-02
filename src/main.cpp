#include <tetris/game.hpp>
#include <tetris/screen.hpp>

using namespace tetris;

int main() {
  Game game{};

  game.main_loop();

  return 0;
}
