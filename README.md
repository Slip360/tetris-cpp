# 🎮 Cross-Platform Tetris in C++

A modular, cross-platform implementation of the classic Tetris game written in C++. Designed for educational clarity, extensibility, and multiplatform input support (Windows and Linux).

---

## 🚀 Features

- ✅ Piece rotation and collision detection
- ✅ Line clearing and game over logic
- ✅ Cross-platform input handling (`conio.h` for Windows, `termios` for Linux)
- ✅ Clean class-based architecture (`Board`, `Tetromino`, `Controls`, `Game`)
- ✅ Organized source structure for scalability

---

## 🧱 Dependencies

- C++17 or higher
- Compatible with `g++`, `clang++`, or MSVC
- No external libraries required

---

## 🛠️ Build Instructions

### Linux / macOS

```bash
g++ -std=c++17 main.cpp -o tetris
./tetris
```

### Windows (MinGW or MSVC)
```
g++ -std=c++17 main.cpp -o tetris.exe
tetris.exe
```
