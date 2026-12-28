#pragma once

#include <string>
#include <vector>

namespace tetris {

constexpr unsigned default_height = 80;
constexpr unsigned default_width = 60;

class Screen {
private:
  unsigned height_ = default_height;
  unsigned width_ = default_width;

  std::vector<char> buffer_; // Modifiable buffer
  std::string frame_;        // Preallocated on constructor for atomic string
                             // construction in draw

public:
  Screen(unsigned height, unsigned width);

  Screen(const Screen &other) = delete;
  Screen &operator=(const Screen &other) = delete;

  Screen(Screen &&other) = delete;
  Screen &operator=(Screen &&other) = delete;

  ~Screen();

  char &at(unsigned x, unsigned y);

  char &operator[](unsigned idx);

  void draw();
};

} // namespace tetris
