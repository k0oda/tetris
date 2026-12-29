#include <chrono>
#include <include/tetris/screen.hpp>
#include <thread>

using namespace tetris;

void draw_stack(Screen &screen, unsigned x, unsigned y, unsigned fh,
                unsigned fw) {
  Figure border1 = Figure::make_box(fh, fw, x, y);
  screen.place_figure(border1);

  screen.draw();
  std::this_thread::sleep_for(std::chrono::milliseconds(500));

  Figure border2 = Figure::make_box(fh, fw, x - 1, y - 1, L' ');
  screen.place_figure(border2);

  screen.draw();
  std::this_thread::sleep_for(std::chrono::milliseconds(500));

  Figure border3 = Figure::make_box(fh, fw, x - 2, y - 2, L' ');
  screen.place_figure(border3);

  screen.draw();
}

int main() {
  Screen screen{};

  unsigned x = 20;
  unsigned y = screen.height() / 2;

  unsigned fh = 10, fw = 20;

  while (true) {
    draw_stack(screen, x, y, fh, fw);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    draw_stack(screen, x + 30, y, fh, fw);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    screen.clear();
  }

  return 0;
}
