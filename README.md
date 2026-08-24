# GomokuRemater

Remaster Gomoku using [NeoSekaiEngine](https://github.com/hailiang194/NeoSekaiEngine) v0.3.0.

A classic 15x15 Gomoku (Five in a Row) game for two local players. Black moves first; the first
player aligning five stones horizontally, vertically, or diagonally wins.

## Features

- 15x15 traditional board with star points and wooden texture
- Mouse click to place stones on intersections, with hover preview
- Win detection in all 4 directions with winning line highlight
- Last move marker, move counter, and turn indicator
- Undo (`U`), restart (`R`), menu (`Esc`)
- Menu / playing / game over screens

## Requirements

- git
- [CMake](https://cmake.org/download/) >= 3.0
- A C++ compiler (GCC, Clang or MSVC)
- OpenGL / X11 development packages on Linux (see the engine's `scripts/pre-installer/`)
- [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) (for Web platform only)

## Build (Desktop)

```sh
mkdir build && cd build
cmake ..
make
```

The executable is generated at `build/out/Gomoku`.

## Build (Web)

At the project root:

```sh
emcmake cmake -S . -B build -DPLATFORM=Web -DBUILD_SHARED_LIBS=0
cd build && make PLATFORM=PLATFORM_WEB -B
```

Serve `build/bin` with any HTTP server and open `Gomoku.html`:

```sh
python3 -m http.server 8080
# then visit http://localhost:8080/Gomoku.html
```

## Controls

| Input | Action |
|-------|--------|
| Left Click | Place stone |
| Space | Start / play again |
| U | Undo last move |
| R | Restart game |
| Esc | Back to menu |

## Project Structure

```
GomokuRemater/
├── CMakeLists.txt            # Root CMake file
├── src/
│   ├── CMakeLists.txt        # Game target configuration
│   └── GomokuApp.cpp         # Gomoku game implementation
├── assets/                   # Game assets
└── NeoSekaiEngine-0.3.0/     # Vendored NeoSekaiEngine v0.3.0
```
