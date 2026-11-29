## Requirements

- C++17-compatible compiler
- CMake 3.16 or newer
- OpenGL and GLU development libraries
- Internet access on the first CMake configure, to download GLFW through CMake FetchContent

### Linux
On Ubuntu or Debian Linux, install the compiler, CMake, and OpenGL development libraries with:

```bash
sudo apt update
sudo apt install build-essential cmake libgl1-mesa-dev libglu1-mesa-dev \
	libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev \
	libwayland-dev libxkbcommon-dev
```

### Windows

Install:

- Visual Studio 2022 with the **Desktop development with C++** workload and a Windows SDK
- CMake 3.16 or newer
- Internet access on the first configure so CMake can download GLFW

## Build and Run

### Windows

Open PowerShell in the repository root and run:

```powershell
# Configure the project
cmake -S . -B build

# Compile the application
cmake --build build --config Release

# Launch the application
.\build\bin\app.exe
```

### Linux

Run these commands from root:

```bash
# Remove existing build artifacts for a clean build (optional)
rm -rf build

# Configure the project
cmake -S . -B build

# Compile the application
cmake --build build -j"$(nproc)"

# Launch the application
./build/bin/app
```

## Project Layout

```text
assets/       Textures and other project assets
include/      Texture, image-loading, and model support code
src/          Application and project class source/header files
CMakeLists.txt
```