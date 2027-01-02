# Tetris

TUI Tetris implemented in C++.

## About

Tetris is a puzzle computer game, where falling pieces (tetrominoes) must be arranged into a stack.

Once a horizontal line of the playfield is filled with blocks it disappears, granting points and clearing space.

The objective is to score as many points as possible while keeping the stack from reaching the top, at which point the game ends.

### Compatibility
> This game is designed for UNIX-like systems.
> It will not work properly on Windows.

## Build

### Prerequisites

- A C++ compiler with C++20 support (e.g., `g++` or `clang++`)
- [Meson](https://mesonbuild.com/) and [Ninja](https://ninja-build.org/)

```sh
meson setup build
meson compile -C build
```

## Usage

```sh
./build/tetris
```

### Controls

* `←` / `→`: Move active tetromino left or right.
* `↑`: Rotate active tetromino.
* `↓`: Soft drop (active tetromino moves downwards faster, granting 1 point per line passed).
* `Space`: Hard drop (active tetromino falls straight to bottom, granting 2 points per line passed).
* `Q` / `Esc`: Exit.

## License

Copyright (c) 2027 Eugene Kuleshov.

This project is licensed under the MIT License - see [LICENSE](LICENSE) file for details.

## Credits

Shout-out [Alexey Pajitnov](https://en.wikipedia.org/wiki/Alexey_Pajitnov).
