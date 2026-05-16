# ParticleSandbox

A 2D falling sand simulation (cellular automata) built with C++17 and Qt 6.

## Project Overview

`ParticleSandbox` is a desktop application that simulates the behavior of various materials like sand, water, fire, and acid on a grid. Each particle follows specific rules to interact with its neighbors, creating complex emergent behaviors.

### Main Technologies
- **Language:** C++17
- **Framework:** Qt 6 (Widgets module)
- **Build System:** CMake (minimum version 3.16)

### Architecture
- **`Sandbox` (`src/Sandbox.hpp/cpp`)**: The core simulation engine. Manages a grid of `Particle` objects and orchestrates the update loop.
- **`ParticleBehavior` (`src/behaviors/`)**: A polymorphic system where each material has its own behavior class (e.g., `SandBehavior`, `WaterBehavior`). This decouples material logic from the main engine.
- **`SandboxWidget` (`src/SandboxWidget.hpp/cpp`)**: A custom Qt widget that handles the rendering of the simulation grid to the screen and processes mouse input.
- **`MainWindow` (`src/MainWindow.hpp/cpp`)**: The main GUI window that contains the simulation viewport and various controls.
- **`Particle` (`src/Particle.hpp`)**: A struct defining the properties of a single cell (type, color, temperature, lifetime, etc.).

## Simulation Systems

### Movement & Interaction
- **Granular Solids**: Stack and slide down slopes (Sand, GunPowder, Stone).
- **Fluids**: Flow downwards and spread horizontally (Water, Oil, Acid, Lava).
- **Gases**: Rise and expand with random walk patterns (Steam, Gas, Fire).
- **Update Order**: Bottom-to-top with randomized horizontal bias to prevent artifacts.

### Temperature Simulation
The simulation implements a realistic thermal model:
- **Conduction**: Heat transfers between adjacent particles.
- **Phase Changes**: Materials change state based on temperature (e.g., Ice melts at 0°C, Water boils at 100°C, Stone melts at 1000°C).
- **Insulation**: `Empty` cells act as thermal insulators to slow down entropy.
- **Heat Sources**: `Fire` and `Lava` act as active heat sources.

## Material Types
- **Sand**: Standard falling solid.
- **Water**: Fluid that boils into Steam at 100°C.
- **Wall**: Static, indestructible, and heat-resistant barrier.
- **Acid**: Corrosive fluid that dissolves most materials on contact.
- **Fire**: Intense heat source that rises and flickers.
- **Steam**: Hot gas that rises, fades, and can condense back into Water.
- **Oil**: Flammable fluid that ignites at 200°C or via contact with fire.
- **Lava**: High-viscosity hot fluid that solidifies into Stone below 800°C.
- **Wood**: Burnable solid that propagates fire and turns into Steam/Fire when ablaze.
- **GunPowder**: Highly volatile solid that burns/explodes rapidly.
- **Stone**: Heavy solid that melts into Lava at 1000°C.
- **Ice**: Cold solid that melts into Water at 0°C.
- **Gas**: Diffusive gas with a random expansion pattern.
- **Empty**: Representation of air/vacuum; acts as a thermal insulator.

## Building and Running

### Prerequisites
- C++17 compatible compiler (GCC, Clang, or MSVC)
- Qt 6 Development Libraries (specifically `Qt6Widgets`)
- CMake 3.16+

### Build Commands
```bash
mkdir build
cd build
cmake ..
make
```

### Running the Application
```bash
./build/ParticleSandbox
```

## Development Conventions

### Coding Style
- **Member Variables**: Prefixed with `m_` (e.g., `m_width`, `m_grid`).
- **Modern C++**: Prefers `std::unique_ptr` for behavior management and `std::vector` for grid storage.
- **Qt Integration**: Uses signals/slots; `CMAKE_AUTOMOC` is enabled.
