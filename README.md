# Build Instructions

## 1. Requirements

Before building the project, make sure the following tools and libraries are available:

- A C++ compiler with **C++17 support**.
- **CMake 3.16 or newer**.
- **OpenGL and GLU development libraries**.
- An internet connection during the first CMake configuration, as GLFW is downloaded automatically using CMake FetchContent.

### Linux (Ubuntu / Debian)

Install the required compiler, build tools, CMake, and OpenGL development libraries using:

```bash
sudo apt update
sudo apt install build-essential cmake libgl1-mesa-dev libglu1-mesa-dev \
    libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev \
    libwayland-dev libxkbcommon-dev
```

### Windows

Install the following:

- **Visual Studio 2022** with the *Desktop development with C++* workload.
- A compatible Windows SDK (included with the Visual Studio workload).
- **CMake 3.16 or newer**.
- An internet connection during the first CMake configuration to download GLFW.

## 2. Build and Run

Run the commands below from the project's root directory (the directory containing `CMakeLists.txt`).

### Windows

Open PowerShell in the project root and execute:

**Step 1: Configure the project**

```powershell
cmake -S . -B build
```

**Step 2: Build the application**

```powershell
cmake --build build --config Release
```

**Step 3: Run the application**

```powershell
.\build\bin\Release\app.exe
```

> If the executable is generated directly inside `build\bin` instead, run `.\build\bin\app.exe`.

### Linux (Ubuntu / Debian)

**Step 1: Configure the project**

```bash
cmake -S . -B build
```

**Step 2: Build the application**

```bash
cmake --build build -j"$(nproc)"
```

**Step 3: Run the application**

```bash
./build/bin/app
```

> To perform a clean build, remove the existing build directory before configuring the project:

```bash
rm -rf build
```

## 3. Project Structure

The project contains the following main directories and files:

```text
project-root/
│
├── assets/          # Textures, 3D models, and other resources
├── include/         # Header files and supporting declarations
├── src/             # Application source and implementation files
├── CMakeLists.txt   # CMake build configuration
└── README.md        # Project instructions
```