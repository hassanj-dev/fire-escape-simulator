# Fire Escape Simulator

A 3D top-down survival game written in **C++17** with **raylib**. A fire has broken out in a building: guide every survivor to the green exit before the flames, the smoke and the clock get to you.

> University project, built to demonstrate object-oriented design: inheritance, polymorphism, composition, const-correctness, a game state machine and file-based level loading.

<p align="center">
  <img src="Docs/Screenshots/gameplay.png" alt="Fire Escape Simulator gameplay" width="450">
</p>

---

## Table of Contents

- [Features](#features)
- [Gameplay](#gameplay)
- [Controls](#controls)
- [Getting Started](#getting-started)
- [Level Format](#level-format)
- [Architecture](#architecture)
- [Project Structure](#project-structure)
- [Configuration](#configuration)
- [Credits](#credits)

---

## Features

- **Dynamic fire system**: new fires appear over time and existing ones spread to neighbouring tiles (capped at 16 active fires).
- **NPC survivors** that follow the player, navigate around walls using **BFS pathfinding**, and avoid crowding each other.
- **Items**: first-aid kits (instant heal) and fire extinguishers (limited charges, used with `E`).
- **Level loading from a text file**: edit `level1.txt` to design your own building.
- **Visual feedback**: particle-based flames, smoke fog near fire, red damage flash, textured walls and floors, 3D character models, trees, road and vehicles.
- **Sound**: footsteps, hurt sound, extinguisher hiss, and fire crackle that gets louder near flames.
- **Scoring**: score is based on remaining health and time; the high score is saved to `highscore.txt`.
- **Resizable window** with `F11` borderless fullscreen.

## Gameplay

**Goal:** bring the player and **all living NPCs** into the green **EXIT** zone (south-east corner) before time runs out.

| Condition | Result |
|-----------|--------|
| Player and every living NPC in the exit, at least one NPC alive | **Win** |
| Player health reaches 0 | **Lose** |
| Timer (150 s) reaches 0 | **Lose** |

NPCs can die in the fire. The game continues if an NPC dies, but you need at least one survivor to win. Rescued and lost counts are shown in the HUD.

## Controls

| Key | Action |
|-----|--------|
| `W` `A` `S` `D` | Move |
| `E` | Use held item (extinguisher) |
| `ESC` | Return to menu |
| `F11` | Toggle fullscreen |
| `ENTER` / mouse | Menu selection |
| `R` | Retry (on win/lose screens) |

Walk over an item to pick it up. First-aid kits are used instantly; extinguishers are held and fired with `E`.

## Getting Started

### Prerequisites

- A C++17 compiler (MinGW-w64 / g++ on Windows)
- [raylib](https://www.raylib.com/) installed and visible to your compiler
- `make`

### Build and run

```bash
git clone https://github.com/hassanj-dev/fire-escape-simulator.git
cd fire-escape-simulator
git checkout visual-upgrade   # or main, once merged
make run
```

Run the game from the project root so it can find the `assets/` folder and `level1.txt`.

If you only want to build:

```bash
make
```

## Level Format

Levels are plain text files. Each character is one 2 x 2 unit tile.

| Char | Meaning |
|------|---------|
| `#` | Wall |
| `.` | Empty floor |
| `P` | Player start (required) |
| `E` | Exit zone (required, can span several tiles) |
| `N` | NPC survivor |
| `F` | Starting fire |
| `H` | First-aid kit |
| `X` | Fire extinguisher |

If `level1.txt` is missing, the game falls back to a small built-in 20 x 20 map.

## Architecture

The game is built around a small set of classes with clear responsibilities.

```
Game (state machine: MENU / PLAYING / WIN / LOSE)
 ├── Building        walls, exit zone, navigation grid, BFS pathfinding
 ├── Player          movement, health, held item
 ├── Entity (abstract)
 │    ├── Fire       damage, spreading
 │    └── NPC        follows player, pathfinding, burn damage
 ├── Item (abstract)
 │    ├── FirstAidKit
 │    └── FireExtinguisher
 ├── HUD             read-only view of game state (const references)
 ├── ScoreManager    scoring and high score file
 ├── Screens         menu, win, lose and pause screens
 ├── SoundManager    sound effects
 ├── ParticleSystem  flame particles
 ├── Scenery         ground, road, trees, vehicles
 ├── StaticModel     cached 3D model drawing
 └── CharacterModel  animated character models
```

Key design ideas:

- **Polymorphism:** `Game` updates, draws and interacts with every `Entity` and `Item` through the base class, without knowing whether it is a fire or an NPC.
- **Composition:** `Game` owns `Building`, `Player`, `HUD`, `ScoreManager` and `SoundManager`.
- **Ownership:** entities and items are held in `std::unique_ptr` containers.
- **Const-correctness:** `HUD` receives `const` references and can only read game state.

UML diagrams are in [`Docs/`](Docs/) (`UML_Architecture.png`, `UML_Hierarchy.png`).

## Project Structure

```
FireEscapeSimulator/
├── assets/          models, textures and sounds
├── Docs/            report, UML diagrams, screenshots
├── src/             all C++ source files
├── level1.txt       level map
├── Makefile
└── README.md
```

## Configuration

Gameplay constants are at the top of `src/Game.cpp`:

| Constant | Default | Description |
|----------|---------|-------------|
| `GAME_TIME` | `150` | Time limit in seconds |
| `FIRE_SPAWN_EVERY` | `8` | Seconds between new fires |
| `MAX_FIRES` | `16` | Maximum fires at once |
| `PICKUP_RADIUS` | `1.0` | Item pickup distance |
| `DEBUG_KEYS` | `false` | Enables cheat keys (`H` damage, `1` win, `2` lose) |

## Team

| Name | GitHub |
|------|--------|
| Hassan | [@hassanj-dev](https://github.com/hassanj-dev) |
| Abdullah Shahzad | [@AbdullahShahzad0705](https://github.com/AbdullahShahzad0705) |
| Najam Ali | [@najamali7869](https://github.com/najamali7869) |

## Credits

- **3D models and textures:** [Kenney](https://kenney.nl) asset packs (Car Kit and Nature Kit), released under CC0 (public domain). Thank you, Kenney!
- **Game engine and graphics library:** [raylib](https://www.raylib.com/) by Ramon Santamaria and contributors (zlib license).
- **Tools:** Visual Studio Code, MinGW-w64 (g++), GNU Make, Git and GitHub.
- **AI assistance:** parts of the code were developed with help from Claude (Anthropic).
- **Sound effects:** footsteps, hurt and extinguisher hiss. Add the source and license of your `.ogg` files here.