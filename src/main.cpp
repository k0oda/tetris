#include <chrono>
#include <include/tetris/screen.hpp>
#include <thread>

using namespace tetris;

int main() {
  Screen scr{};

  unsigned h = scr.height(), w = scr.width();

  for (unsigned i = 0; i < h * w; i++) {
    scr[i] = '#';
  }

  unsigned curpos{}, prevpos{};

  while (true) {
    prevpos = curpos;
    curpos++;

    if (curpos >= (h * w) - 1)
      curpos = 0;

    scr[curpos] = '+';
    scr[prevpos] = '#';
    scr.draw();

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }

  return 0;
}
