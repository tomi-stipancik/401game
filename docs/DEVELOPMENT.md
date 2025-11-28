# Forest Ranger - Development Guide

## Project Setup

This is a 2D top-down exploration game about a forest ranger solving missing person cases. Built with SDL2 for cross-platform compatibility.

### Prerequisites

- **macOS**: Install dependencies via Homebrew
  ```bash
  brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer sdl2_net cmake
  ```

- **Ubuntu/Debian**:
  ```bash
  sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev libsdl2-net-dev cmake build-essential
  ```

- **Windows** (Command Line Setup):
  1. **Install MinGW-w64** via [MSYS2](https://www.msys2.org/):
     ```bash
     # In MSYS2 terminal
     pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-make
     pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_image mingw-w64-x86_64-SDL2_ttf mingw-w64-x86_64-SDL2_mixer mingw-w64-x86_64-SDL2_net
     ```
  2. Add `C:\msys64\mingw64\bin` to your system PATH
  3. Use regular Command Prompt or PowerShell for development

  **Alternative**: Use [vcpkg](https://vcpkg.io/) with Visual Studio Build Tools (CLI only)
  ```cmd
  vcpkg install sdl2 sdl2-image sdl2-ttf sdl2-mixer sdl2-net
  ```

## Development Workflow

### Initial Build

#### macOS/Linux:
1. **Create build directory** (only needed once):
   ```bash
   mkdir build && cd build
   ```

2. **Generate build files** (only needed once or when CMakeLists.txt changes):
   ```bash
   cmake ..
   ```

3. **Build the project**:
   ```bash
   make
   ```

4. **Run the game**:
   ```bash
   ./ForestRanger
   ```

#### Windows (Command Line):
1. **Create build directory** (only needed once):
   ```cmd
   mkdir build && cd build
   ```

2. **Generate Makefiles** (with MSYS2/MinGW):
   ```cmd
   cmake .. -G "MinGW Makefiles"
   ```

3. **Build the project**:
   ```cmd
   mingw32-make
   ```

4. **Run the game**:
   ```cmd
   ForestRanger.exe
   ```

### Daily Development Process

#### macOS/Linux:
When you make changes to source code:

```bash
# From the build directory
make && ./ForestRanger
```

Or as a one-liner from project root:
```bash
cd build && make && ./ForestRanger
```

#### Windows (Command Line):
```cmd
cd build
mingw32-make && ForestRanger.exe
```

### When to Regenerate Build Files

Re-run `cmake ..` when you:
- Add new source files
- Add new libraries
- Modify CMakeLists.txt
- Add new directories to the project

#### macOS/Linux:
```bash
cd build
cmake .. && make
```

#### Windows (Command Line):
```cmd
cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

### Clean Build (when things go wrong)

#### macOS/Linux:
```bash
cd build
rm -rf *
cmake ..
make
```

#### Windows (Command Line):
```cmd
cd build
rmdir /s /q *
cmake .. -G "MinGW Makefiles"
mingw32-make
```

## Project Structure

```
401game/
├── src/               # Source code
│   ├── core/          # Main game loop, utilities
│   ├── game/          # Game logic (entities, investigation, dialogue)
│   ├── graphics/      # Rendering, sprites, camera
│   ├── network/       # Multiplayer client/server
│   └── ui/            # Menus, HUD, inventory
├── assets/            # Game assets
│   ├── sprites/       # Character and environment sprites
│   ├── maps/          # Forest areas, building layouts
│   └── audio/         # Music, sound effects, ambient sounds
├── build/             # Compiled files (auto-generated)
└── docs/              # Documentation

```

## Quick Commands

### macOS/Linux:
- **Build and run**: `cd build && make && ./ForestRanger`
- **Clean build**: `cd build && rm -rf * && cmake .. && make`
- **Check if libraries are installed**: `pkg-config --cflags sdl2`

### Windows (Command Line):
- **Build and run**: `cd build && mingw32-make && ForestRanger.exe`
- **Clean build**: `cd build && rmdir /s /q * && cmake .. -G "MinGW Makefiles" && mingw32-make`

## Troubleshooting

### "Library not found" errors
- Ensure SDL2 libraries are installed: `brew list | grep sdl`
- Regenerate build files: `cd build && cmake ..`

### "Header file not found" errors
- Check include paths in your IDE
- The compiler should find headers automatically via pkg-config

### Build fails after adding new files
- Regenerate build files: `cd build && cmake .. && make`

## Development Tips

- Always work from the `build/` directory for compilation
- Use `make -j4` for faster parallel compilation
- Assets are automatically copied to build directory
- The executable looks for assets in the same directory it's run from