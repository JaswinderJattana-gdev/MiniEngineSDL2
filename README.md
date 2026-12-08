# MiniEngineSDL2

A lightweight 2D game engine built with C++20 and SDL2, featuring custom engine systems, an integrated level editor and a playable top-down mech shooter.

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C) ![SDL2](https://img.shields.io/badge/SDL-2-1D6F9D) ![CMake](https://img.shields.io/badge/Build-CMake-064F8C) ![Platform](https://img.shields.io/badge/Platform-Windows-555555)

![MiniEngineSDL2 level editor](screenshots/05_level_editor_test2_overview.png)

## Overview

MiniEngineSDL2 explores the full workflow of building a game engine, developing tools on top of it and using those tools to create playable levels. Rather than relying on an existing game engine, the project implements its core rendering, input, collision, navigation and gameplay systems in C++ using SDL2.

The application includes two modes:

- **Sandbox:** A mech combat test facility for demonstrating gameplay and engine systems.
- **Level Editor:** An interactive tool for constructing, configuring, exporting and playtesting custom levels.

## Features

### Core engine

- Fixed-timestep game loop
- Scene management with push, pop and scene replacement
- Action-based input mapping
- Modular engine systems and shared engine context
- Cached texture loading through an asset manager
- Logical resolution scaling and debug rendering

### Rendering and gameplay

- 2D camera tracking and world-space rendering
- Sprite sheets and animation, with independently aimed mech turret
- Collision detection and axis-separated collision resolution
- Weapon, projectile, health and enemy systems
- Dash mechanic, camera shake and particle effects
- Supply crates, enemy health bars and level exit gates

![Sandbox combat](screenshots/02_sandbox_cover_course.png)

### Enemy AI and navigation

- Grid-based A* pathfinding with cached paths
- Obstacle-aware navigation and agent clearance
- Diagonal movement and line-of-sight path smoothing
- Configurable enemy patrol regions and health
- Debug visualization of walkable and blocked navigation cells

![Navigation grid debug visualization](screenshots/04_debug_navigation_grid.png)

### Integrated level editor

- Drag-and-drop asset library containing walls, guard bots, supply crates, player spawns and exit gates
- Object selection, movement and deletion
- Resizable segmented walls and grid-based placement
- Adjustable enemy health and patrol region handles
- Level loading, exporting and direct playtesting
- Plain-text level data shared between the editor and gameplay systems

![Enemy properties and patrol region editing](screenshots/03_level_editor_enemy_zone.png)

### Custom level gameplay

Levels created in the editor can be played directly using the same collision, combat and navigation systems as the sandbox.

![Custom level combat and exit gate](screenshots/06_combat_exit_gate.png)

## Engine architecture

| System | Responsibility |
| --- | --- |
| `Engine` | Application lifecycle and fixed-timestep update loop |
| `SceneManager` | Menu, sandbox, editor and pause scene transitions |
| `Input` / `InputMap` | Input handling and action mapping |
| `Renderer` / `WorldRender2D` | Rendering and world visualization |
| `Camera2D` | Camera movement and world-to-screen transformations |
| `AssetManager` / `SpriteSheet` | Texture caching and sprite assets |
| `CollisionWorld2D` | Collision detection and resolution |
| `NavigationGrid2D` | Grid navigation and pathfinding |
| `EnemySystem2D` / `TargetSystem2D` | Enemy behavior and targeting |
| `WeaponSystem2D` / `BulletSystem2D` | Weapons and projectiles |
| `HealthSystem2D` | Health management |
| `ParticleSystem2D` | Visual effects |
| `TimerManager2D` | Gameplay timers |
| `LevelIO` / `LevelData` | Level serialization and loading |
| `EditorScene` / `EditorUI` | Level construction and editor interface |

## Project structure

```text
MiniEngineSDL2/
├── src/
│   ├── engine/          # Core engine and gameplay systems
│   ├── game/            # Menu, sandbox, editor and pause scenes
│   └── main.cpp         # Application entry point
├── assets/              # Sprites and level data
├── screenshots/         # Project showcase images
├── CMakeLists.txt       # Build configuration
├── CMakePresets.json    # Debug and release presets
├── vcpkg.json           # Dependencies
└── export_readme.txt   # Portable build instructions
```

## Controls

### Gameplay

| Input | Action |
| --- | --- |
| WASD / Arrow keys | Move |
| Mouse | Aim turret |
| Space | Fire |
| Shift | Dash |
| P | Pause |
| Esc | Return to menu |
| F1 | Toggle debug overlay |

### Level editor

| Input | Action |
| --- | --- |
| Drag from asset library | Place an object |
| Drag an existing object | Move it |
| Drag wall handles | Resize a wall |
| Drag orange zone handles | Resize enemy patrol region |
| + / − buttons | Adjust selected enemy health |
| Delete | Remove selected object |
| F5 | Export level |
| F6 | Playtest level |
| Esc | Return to menu |

## Download and run

Windows builds will be available on the [GitHub Releases page](https://github.com/JaswinderJattana-gdev/MiniEngineSDL2/releases) once published.

Extract the release archive and run the included executable. Keep the `assets/` directory and any included runtime DLLs alongside the executable.

## Build from source

### Requirements

- Windows with Visual Studio and the Desktop development with C++ workload
- C++20-compatible compiler
- CMake (3.23 or newer for the included presets)
- Ninja
- vcpkg and SDL2

Clone the repository:

```powershell
git clone https://github.com/JaswinderJattana-gdev/MiniEngineSDL2.git
cd MiniEngineSDL2
```

The existing CMake presets expect vcpkg at `C:/vcpkg`. If your installation is elsewhere, update the `CMAKE_TOOLCHAIN_FILE` paths in `CMakePresets.json` accordingly.

From a Visual Studio Developer PowerShell, configure and build the Release configuration:

```powershell
cmake --preset vs-x64-release
cmake --build --preset build-release
```

CMake copies assets and runtime DLLs into the executable directory and also prepares a portable export under `export/MechShooter_Level01/`. Run the executable from its containing directory.

## Additional screenshots

| Main menu | Combat engagement |
| --- | --- |
| ![Main menu](screenshots/01_main_menu.png) | ![Mech combat](screenshots/07_combat_engagement.png) |

## Future improvements

- Expanded level editor tools and asset library
- Additional enemy behaviors and gameplay systems
- Further rendering and navigation optimizations
- Improved level validation and portability

## Project background

Developed as an academic game development project exploring object-oriented C++, game engine architecture and custom development tools.

Repository maintained by [Jaswinder Singh](https://github.com/JaswinderJattana-gdev).

## License

See the [LICENSE](LICENSE) file for repository licensing information.
