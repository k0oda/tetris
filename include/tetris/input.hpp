#pragma once

#include <optional>
#include <termios.h>

namespace tetris {

enum class Key {
  None,
  Up,
  Down,
  Left,
  Right,
  Space,
  Enter,
  Escape,
  Quit,
  Char
};

struct InputEvent {
  Key key = Key::None;
  char ch = '\0';
};

class Input {
public:
  Input();

  Input(const Input &other) = delete;
  Input &operator=(const Input &other) = delete;

  Input(Input &&other) = delete;
  Input &operator=(const Input &&other) = delete;

  ~Input();

  std::optional<InputEvent> read(int timeout_ms = 0) const;

private:
  termios orig_termios_;
  bool is_raw_mode_ = false;
};

} // namespace tetris
