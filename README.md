# ShaderDNA

**Procedural shaders meet genetic algorithms.**

[![Build and Test](https://github.com/sgtPepper815/ShaderDNA/actions/workflows/build.yml/badge.svg)](https://github.com/sgtPepper815/ShaderDNA/actions/workflows/build.yml)
![C++](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=cplusplus)
![OpenGL](https://img.shields.io/badge/OpenGL-3.3-5586A4?style=for-the-badge&logo=opengl)
![CMake](https://img.shields.io/badge/CMake-Build-064F8C?style=for-the-badge&logo=cmake)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-0078D6?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-In_Development-orange?style=for-the-badge)

![ShaderDNA Preview](shaderdna02.jpg)

ShaderDNA treats the parameters of a procedural shader as DNA. You pick the patterns you like, and the app breeds new ones from them through crossover and mutation, generation by generation.

## Features

- Real-time procedural GLSL patterns, six parents and one offspring
- Genetic crossover and mutation with adjustable rate and strength
- Interactive selection: click patterns to breed only from your favorites
- Live gene editing: tweak the offspring's genes with sliders and color pickers
- Gene locking: keep the genes you like while the rest keeps evolving
- Reproducible runs: every evolution has a seed you can see, reuse or reroll
- Unit tests (GoogleTest) and CI on Windows and Linux

## How it works

Each pattern is defined by a genome:

| Gene | Range | Effect |
|---|---|---|
| Frequency | 6 – 18 | Density of the pattern |
| Distortion | 0.5 – 3.5 | Deformation of the pattern |
| Speed | 0 – 7 | Animation speed |
| Color A / B | 0 – 1 (RGB) | The two colors of the pattern |

An offspring takes each gene from a random parent, then every gene may mutate within its range. **New generation** breeds six new parents from your favorites. Without favorites, the current offspring becomes the first parent and the rest are bred from the whole population.

A **locked** gene keeps the offspring's current value in all new parents and the new offspring, so only the unlocked genes evolve. Locks stay set until you clear them. A new seed starts fresh patterns, and the locks then apply to the new offspring from the next generation on.

## Build

CMake downloads GLFW, GLM, Dear ImGui and GoogleTest automatically. GLAD is included.

**Windows:** Visual Studio with *Desktop development with C++* (includes CMake and Ninja). Open the folder in Visual Studio and pick the **x64 Release** preset, or run from the *x64 Native Tools Command Prompt*:

```bat
cmake --preset x64-release
cmake --build out/build/x64-release
out\build\x64-release\ShaderDNA\ShaderDNA.exe
```

**Linux (Ubuntu):**

```sh
sudo apt install cmake ninja-build g++ libwayland-dev libxkbcommon-dev xorg-dev libgl1-mesa-dev
cmake --preset linux-release
cmake --build out/build/linux-release
./out/build/linux-release/ShaderDNA/ShaderDNA
```

**Tests:**

```sh
ctest --test-dir out/build/<preset> --output-on-failure
```

## Usage

- **Settings** (left): generation, seed, new seed / apply seed, mutation rate and strength, **New generation**
- **Offspring** (in Settings): sliders and color pickers for every gene, each with a lock checkbox
- **Main viewport** (top): the offspring
- **Shader view** (bottom): the six parents

Click any pattern to mark it as a favorite. Press `ESC` to quit.

## Project structure

```text
ShaderDNA/
├── ShaderDNA/          # application
│   ├── Genome.*, DNA.h # evolution logic (library ShaderDNACore)
│   ├── Renderer.*      # window, OpenGL, main loop
│   ├── GUI.*           # Dear ImGui interface
│   └── shader/         # GLSL shaders
├── tests/              # GoogleTest unit tests
└── .github/workflows/  # CI for Windows and Linux
```

## Roadmap

- [x] Procedural shaders, crossover, mutation
- [x] Interactive selection over multiple generations
- [x] Seeds for reproducible runs
- [x] Unit tests and CI (Windows, Linux)
- [x] Interactive gene editing
- [x] Gene locking
- [x] Genome saving and loading
- [ ] Image and animation export
- [ ] Additional procedural shader types
- [ ] Shader hot reload
