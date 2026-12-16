# Architecture

A short map of how ShaderDNA is put together.

```mermaid
flowchart TD
    Main[Main.cpp] --> Renderer
    Renderer --> GUI
    Renderer --> Genome
    Renderer --> ShaderLoader
    GUI --> Genome
    ShaderLoader --> Paths
    subgraph Core["ShaderDNACore (library)"]
        Genome
        DNA[DNA.h]
    end
    Tests[tests/] --> Core
```

## Components

| File | Responsibility |
|---|---|
| `Main.cpp` | Entry point. Creates the `Renderer`, runs it, reports fatal errors. |
| `Renderer.*` | Window and OpenGL setup, the main loop, cleanup. Owns all state: `Evolution`, `ShaderProgram`, framebuffers, `GUI`. |
| `GUI.*` | Dear ImGui interface: settings window, offspring view, parent views. Renders each DNA into its own framebuffer. |
| `Genome.*` | Evolution logic: random population, crossover, mutation, next generation. Holds the `Evolution` state struct. |
| `DNA.h` | The genome (`DNA`), the value range of every gene (`GeneRange`) and the gene locks (`LockedGenes`). |
| `ShaderLoader.h` | Reads, compiles and links the GLSL shaders. |
| `Paths.*` | Finds the executable's folder (Windows and Linux). |
| `Shaders.h`, `Framebuffer.h` | Small structs for the shader program and render targets. |
| `shader/` | GLSL vertex and fragment shader. |

## One frame

1. `Renderer::run()` starts an ImGui frame.
2. `GUI::Draw()` draws the settings and all patterns. Settings can change `Evolution` directly (mutation sliders, seed buttons).
3. If **New generation** was pressed, `GUI::Draw()` returns `true` and the renderer calls `Genome::advanceGeneration()`. The change is visible from the next frame on.
4. ImGui is rendered and the buffers are swapped.

## State

All evolution state lives in one `Evolution` object, owned by the `Renderer` and passed to the GUI by reference:

- `population`: the six parents
- `child`: the offspring
- `seed`, `rng`: reproducible randomness (`std::mt19937`)
- `parentSelected`, `childSelected`: favorites, reset after each generation and on restart
- `mutationRate`, `mutationStrength`
- `locked`: which genes are locked (`LockedGenes`). After each generation, locked genes in all new parents and the new offspring are set back to the old offspring's values. The flags survive a restart with a new seed, the values do not.

## Build targets

- `ShaderDNACore`: static library with `Genome` and `DNA`. No OpenGL, so it can be tested on its own.
- `ShaderDNA`: the application, links the core, GLFW, GLAD, GLM and ImGui.
- `ShaderDNATests`: GoogleTest unit tests for the core.

CI (`.github/workflows/build.yml`) builds everything and runs the tests on Windows (MSVC) and Linux (GCC) on every push.