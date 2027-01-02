# Tetris

TUI Tetris implemented in C++.

![Gameplay](docs/demo.gif)

## About

Tetris is a puzzle computer game, where falling pieces (tetrominoes) must be arranged into a stack.

Once a horizontal line of the playfield is filled with blocks it disappears, granting points and clearing space.

The objective is to score as many points as possible while keeping the stack from reaching the top, at which point the game ends.

## Requirements

- A Unix-like system (Windows is not supported)
- A terminal with UTF-8 support, at least 22x24 for default field
- A C++ compiler with C++20 support (e.g., `g++` or `clang++`)
- [Meson](https://mesonbuild.com/) and [Ninja](https://ninja-build.org/)

## Build

### Prerequisites

```sh
meson setup build
meson compile -C build
```

## Install

Install for current user (make sure `~/.local/bin` is in your `PATH`):

```sh
meson setup build --wipe --buildtype=release --prefix="$HOME/.local"
meson install -C build
```

To uninstall:

```sh
ninja -C build uninstall
```

## Usage

```sh
tetris [options]
```

| Option                  | Description          | Default |
|-------------------------|----------------------|---------|
| `--difficulty <LEVEL>`  | `easy`, `medium`, `hard` | `easy` |
| `--height <ROWS>`       | Well height, 4–100   | `20`    |
| `--width <COLS>`        | Well width, 4–100    | `10`    |
| `-h`, `--help`          | Show help            |         |

Example:

```sh
tetris --difficulty hard --width 12
```

### Controls

| Key       | Action     |
|-----------|------------|
| `←` / `→` | Move       |
| `↑`       | Rotate     |
| `↓`       | Soft drop  |
| `Space`   | Hard drop  |
| `Q` / `Esc` | Quit     |

## License

Copyright (c) 2027 Eugene Kuleshov.

This project is licensed under the MIT License - see [LICENSE](LICENSE) file for details.

## Credits

Shout-out [Alexey Pajitnov](https://en.wikipedia.org/wiki/Alexey_Pajitnov).
