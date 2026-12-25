# matrixrain

A lightweight terminal Matrix digital rain effect written in modern C++23.

## Requirements

* **OS:** Linux / POSIX-compatible system (`termios`, `ioctl`, POSIX signals)
* **Compiler:** C++23 compatible compiler (`GCC 13+` or `Clang 17+`)
* **Build tool:** GNU Make (optional)
* **Terminal:** ANSI color and UTF-8 support (for Katakana glyphs)

## Build & Run

### Using Make (recommended)

```bash
make && sudo make install
matrixrain
```

### Manual compilation

```bash
g++ -std=c++23 -O2 -Wall -Wextra -pedantic \
    main.cpp random_utils.cpp signals.cpp terminal_guard.cpp \
    matrix.cpp canvas.cpp controller.cpp \
    -o matrixrain
./matrixrain
```

## Options

```text
-c, --color <COLOR>   Color choice (green, blue, cyan, red, purple, yellow)
-v, --version         Show version
-h, --help            Show help
```

## Controls

| Key | Action |
| :--- | :--- |
| `Space`, `p` | Pause / Resume |
| `+`, `-` | Increase / Decrease speed |
| `c` | Change color theme |
| `q`, `Esc` | Exit |

## Demo

https://github.com/user-attachments/assets/80e94657-24b0-4727-ba18-cebbf8373835
