#pragma once

#include <string>
#include <vector>

namespace tetris {

constexpr unsigned default_height = 24;
constexpr unsigned default_width = 80;

class Screen {
public:
  Screen(unsigned height = default_height, unsigned width = default_width);

  Screen(const Screen &other) = delete;
  Screen &operator=(const Screen &other) = delete;

  Screen(Screen &&other) = delete;
  Screen &operator=(Screen &&other) = delete;

  ~Screen();

  char &at(unsigned x, unsigned y);
  char at(unsigned x, unsigned y) const;

  char &operator[](unsigned idx);
  char operator[](unsigned idx) const;

  unsigned height();
  unsigned width();

  void draw();

private:
  unsigned height_;
  unsigned width_;

  std::vector<char> buffer_; // Modifiable buffer
  std::string frame_;        // Preallocated on constructor for atomic string
                             // construction in draw
};

} // namespace tetris
