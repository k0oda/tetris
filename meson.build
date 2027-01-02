project(
  'tetris',
  'cpp',
  version: '0.1.0',
  default_options: [
    'cpp_std=c++20',
    'warning_level=3',
    'buildtype=debug',
  ],
)

executable(
  'tetris',
  'src/main.cpp',
  'src/figure.cpp',
  'src/screen.cpp',
  'src/game.cpp',
  'src/input.cpp',
  include_directories: include_directories('include'),
  install: true,
)
