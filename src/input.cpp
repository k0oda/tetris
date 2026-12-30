#include "include/tetris/input.hpp"

#include <cerrno>
#include <cstring>
#include <optional>
#include <poll.h>
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <termios.h>
#include <unistd.h>

using namespace tetris;

Input::Input() {
  if (tcgetattr(STDIN_FILENO, &orig_termios_) == -1) {
    if (errno == ENOTTY) {
      is_raw_mode_ = false;
      return;
    }

    throw std::runtime_error(
        std::string("Failed to get terminal attributes: ") +
        std::strerror(errno));
  }

  termios raw = orig_termios_;
  raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
  raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
  raw.c_cflag |= (CS8);

  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;

  is_raw_mode_ = true;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
    throw std::runtime_error(std::string("Failed to set terminal attributes") +
                             std::strerror(errno));
  }
}

std::optional<InputEvent> Input::read(int timeout_ms) const {
  pollfd pfd{STDIN_FILENO, POLLIN, 0};

  if (poll(&pfd, 1, timeout_ms) <= 0)
    return std::nullopt;

  char buf[8]{};
  ssize_t n = ::read(STDIN_FILENO, buf, sizeof(buf));
  if (n <= 0)
    return std::nullopt;

  if (buf[0] == '\x1b') {
    if (n >= 3 && buf[1] == '[') {
      switch (buf[2]) {
      case 'A':
        return InputEvent{Key::Up};
      case 'B':
        return InputEvent{Key::Down};
      case 'C':
        return InputEvent{Key::Right};
      case 'D':
        return InputEvent{Key::Left};
      }
    }

    if (n == 1) {
      return InputEvent{Key::Escape};
    }

    return std::nullopt;
  }

  switch (buf[0]) {
  case '\r':
  case '\n':
    return InputEvent{Key::Enter};
  case ' ':
    return InputEvent{Key::Space};
  case 'q':
  case 'Q':
    return InputEvent{Key::Quit};
  default:
    return InputEvent{Key::Char, buf[0]};
  }
}

Input::~Input() {
  if (is_raw_mode_)
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios_);
}
