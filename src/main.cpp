#include "tetris/figure.hpp"
#include <include/tetris/game.hpp>
#include <include/tetris/screen.hpp>

#include <chrono>
#include <thread>

using namespace tetris;

void draw_stack(Screen &screen, unsigned x, unsigned y, unsigned fh,
                unsigned fw) {
  Figure border1 = Figure::make_box(fh, fw);
  screen.place_figure(border1, x, y);

  screen.draw();
  std::this_thread::sleep_for(std::chrono::milliseconds(500));

  Figure border2 = Figure::make_box(fh, fw, L' ');
  screen.place_figure(border2, x - 1, y - 1);

  screen.draw();
  std::this_thread::sleep_for(std::chrono::milliseconds(500));

  Figure border3 = Figure::make_box(fh, fw, L' ');
  screen.place_figure(border3, x - 2, y - 2);

  screen.draw();
}

int main() {
  Screen screen{};
  Game game(&screen, 22, 22);

  game.main_loop();

  return 0;
}
