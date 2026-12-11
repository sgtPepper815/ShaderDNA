# ShaderDNA

**Procedural shaders meet genetic algorithms.**

[![Build and Test](https://github.com/sgtPepper815/ShaderDNA/actions/workflows/build.yml/badge.svg)](https://github.com/sgtPepper815/ShaderDNA/actions/workflows/build.yml)
![C++](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=cplusplus)
![OpenGL](https://img.shields.io/badge/OpenGL-3.3-5586A4?style=for-the-badge&logo=opengl)
![CMake](https://img.shields.io/badge/CMake-Build-064F8C?style=for-the-badge&logo=cmake)
![Platform](https://img.shields.io/badge/Platform-Windows|Linux-0078D6?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)

## About

## Preview

![ShaderDNA Preview](shaderdna.jpg)

ShaderDNA is an experimental graphics application that combines real-time procedural shader rendering with concepts inspired by genetic algorithms.

Instead of manually designing every visual pattern, ShaderDNA represents shader parameters as digital DNA. By generating randomized genomes and combining their attributes through genetic crossover, the application explores new visual variations.

The project brings together computer graphics, evolutionary computation, and generative art in an interactive desktop application.

## Features

- Real-time procedural shader rendering
- Randomized shader DNA generation
- Genetic crossover between shader genomes
- Adjustable mutation rate and strength
- Multiple evolutionary generations
- Interactive selection of favorite patterns for breeding
- Animated procedural patterns
- Six parent shader previews
- Dedicated offspring shader viewport
- Independent framebuffer rendering
- Resizable shader viewports
- Dear ImGui user interface
- FPS monitoring
- Dark mode interface

## How It Works

Each shader is represented by a genome containing several visual parameters.

| Gene | Description |
|---|---|
| Frequency | Controls the density of procedural patterns |
| Distortion | Defines the deformation of visual patterns |
| Speed | Controls animation speed |
| Color A | First color of the shader |
| Color B | Second color of the shader |

The generation process consists of the following steps:

1. Generate a randomized population of shader genomes.
2. Select individual genes from the population.
3. Combine inherited genes into a new offspring genome.
4. Upload the genome parameters to the GPU as shader uniforms.
5. Render the parent shaders and their offspring in real time.

Each gene of an offspring can also mutate. The mutation rate is the chance per gene, the mutation strength limits how far a gene can shift within its range.

Click any pattern, including the offspring, to mark it as a favorite. **New generation** then breeds all six new parents only from your favorites, and a new offspring is created from them. The selection is cleared afterwards.

Without favorites, the current offspring becomes the first parent and the other five parents are bred from the whole previous population.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Core application logic |
| OpenGL 3.3 | Real-time graphics rendering |
| GLSL | Procedural shader programming |
| GLFW | Window and context management |
| GLAD | OpenGL function loading |
| GLM | Mathematical operations |
| Dear ImGui | Graphical user interface |
| CMake | Build system |

## Getting Started

### Requirements

- Windows and a GPU with OpenGL 3.3 support
- [Git](https://git-scm.com/downloads)
- [Visual Studio](https://visualstudio.microsoft.com/downloads/) with the **Desktop development with C++** workload. Keep the **C++ CMake tools for Windows** component selected: it provides CMake and Ninja.
- CMake 3.24 or newer, if you use your own installation instead
- Internet connection for the first build

You do not need to install any libraries. CMake downloads GLFW, GLM, and Dear ImGui automatically, and GLAD is included in the repository.

### 1. Clone the repository

```bat
git clone https://github.com/sgtPepper815/ShaderDNA.git
cd ShaderDNA
```

### 2. Build and run

**Option A: Visual Studio**

1. Choose **File > Open > Folder** and select the cloned `ShaderDNA` folder (the one containing `CMakePresets.json`).
2. Select the **x64 Release** preset in the toolbar and wait until CMake has finished configuring. The first time takes longer because the libraries are downloaded.
3. Select `ShaderDNA.exe` as the startup item and press `Ctrl+F5`.

**Option B: Command line**

Open the **x64 Native Tools Command Prompt for VS** from the Start menu. A normal terminal does not find the compiler. Then run these commands in the cloned folder:

```bat
cmake --preset x64-release
cmake --build out/build/x64-release
out\build\x64-release\ShaderDNA\ShaderDNA.exe
```

For a debug build, replace `x64-release` with `x64-debug`.

### Troubleshooting

| Problem | Solution |
|---|---|
| `cl.exe` is not found | Use the **x64 Native Tools Command Prompt for VS** |
| `cmake` or Ninja is not found | Install **C++ CMake tools for Windows** in the Visual Studio Installer |
| Downloading the libraries fails | Check that Git is installed and GitHub is reachable |
| `Failed to open shader file` | Keep the `shader/` folder next to `ShaderDNA.exe` |
| Shader changes have no effect | Build again: the build copies `shader/` and `assets/` next to the executable |
| CMake still fails after fixing the cause | Delete the `out/` folder and configure again |

### Usage

Launch ShaderDNA to generate a randomized shader population and visualize the resulting offspring.

The interface consists of three main sections:

- **Settings:** Mutation rate and strength, the **New generation** button, background color, and performance information.
- **Main Viewport:** Real-time rendering of the generated offspring.
- **Shader View:** Six parent shader previews.

Press `ESC` to close the application.

## Project Structure

```text
ShaderDNA/
├── CMakeLists.txt
├── CMakePresets.json
└── ShaderDNA/
    ├── Main.cpp
    ├── Renderer.cpp
    ├── Renderer.h
    ├── Genome.cpp
    ├── Genome.h
    ├── DNA.h
    ├── GUI.cpp
    ├── GUI.h
    ├── Framebuffer.h
    ├── ShaderLoader.h
    ├── Shaders.h
    ├── Paths.cpp
    ├── Paths.h
    ├── shader/
    │   ├── shader.vert
    │   └── shader.frag
    ├── assets/
    ├── external/
    └── CMakeLists.txt
```

## Roadmap

Potential future improvements:

- [x] OpenGL rendering pipeline
- [x] Procedural GLSL shaders
- [x] Randomized DNA population
- [x] Genetic crossover
- [x] Multiple shader viewports
- [x] Dear ImGui integration
- [x] Functional genetic mutation
- [x] Interactive parent selection
- [x] Multiple evolutionary generations
- [x] Adjustable mutation rate and strength
- [ ] Interactive gene editing
- [ ] Additional procedural shader types
- [ ] Genome saving and loading
- [ ] Image export
