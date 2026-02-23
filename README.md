## Brain Game - Baso

Game 2D viết bằng C++ dùng OpenGL/GLFW/GLEW, có animation, text rendering (FreeType) và âm thanh (SDL2_mixer).

## Tính năng

- Render sprite 2D bằng OpenGL
- Nhân vật và NPC có animation
- Hiển thị level + thời gian bằng text
- Nhạc nền và hiệu ứng âm thanh
- Popup `Replay` / `Exit` khi game over

## Yêu cầu

- CMake >= 3.10
- Compiler hỗ trợ C++17
- OpenGL
- GLFW
- GLEW
- FreeType
- SDL2
- SDL2_mixer

## Cài dependency (macOS - Homebrew)

```bash
brew install cmake glfw glew freetype sdl2 sdl2_mixer pkg-config
```

## Cài dependency (Windows - MSYS2/MinGW64)

1. Cài MSYS2: https://www.msys2.org/
2. Mở `MSYS2 MinGW 64-bit` terminal, sau đó chạy:

```bash
pacman -Syu
pacman -S --needed mingw-w64-x86_64-toolchain \
  mingw-w64-x86_64-cmake \
  mingw-w64-x86_64-glfw \
  mingw-w64-x86_64-glew \
  mingw-w64-x86_64-freetype \
  mingw-w64-x86_64-SDL2 \
  mingw-w64-x86_64-SDL2_mixer \
  mingw-w64-x86_64-pkgconf
```

## Build và chạy

Chạy từ thư mục gốc project:

```bash
cmake -S . -B build
cmake --build build -j
cd build
./Game2D
```

Lưu ý: game đang load tài nguyên theo đường dẫn tương đối dạng `../assets/...`, nên hãy chạy executable từ thư mục `build/` như trên.

Trên Windows (trong `MSYS2 MinGW 64-bit` terminal), executable thường là:

```bash
./Game2D.exe
```

## Cách chơi

- NPC sẽ di chuyển trước qua các điểm tròn.
- Bạn click vào các điểm tròn để đi lại đúng đường mà NPC đã đi.
- Click sai điểm sẽ `Game Over`.
- Ở màn hình `Game Over`: chọn `Replay` để chơi lại, hoặc `Exit` để thoát game.

## Cấu trúc thư mục

```text
src/
  main.cpp
  audio/
  graphics/
  scenes/
assets/
  Textures/
  Sounds/
CMakeLists.txt
```
