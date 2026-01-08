# Ski Descent - Nintendo DS Game

**EPFL BA5 Embedded Systems Course (EE-310) Final Project**

A fast-paced skiing game developed for the Nintendo DS using R4 cartridge.

---

## Project Overview

Ski Descent is a retro-style skiing game where the player controls a skier descending a mountain slope while avoiding randomly generated obstacles (trees, rocks, and snowmen). The game was developed as part of the **EE-310 Systèmes Embarqués Microprogrammés** course at EPFL.

### Game Preview

```
+------------------+       +------------------+
|   TOP SCREEN     |       |  BOTTOM SCREEN   |
|                  |       |                  |
|  Score: 150      |       |  [PLAY] [PAUSE]  |
|  High: 320       |       |                  |
|                  |       |    Speed: Med    |
|    🌲  ⛷️  🪨     |       |   [UP]  [DOWN]   |
|                  |       |                  |
|    Gameplay      |       |    Best: 320     |
+------------------+       +------------------+
```

---

## Technical Implementation

### Hardware Features Used

| Category | Peripheral | Implementation |
|----------|------------|----------------|
| **Mandatory** | ARM9 Processor | Game logic, graphics rendering, input handling |
| **Mandatory** | ARM7 Processor | Audio mixing via MaxMod library |
| **Mandatory** | Hardware Timers | Obstacle spawn timing with interrupt |
| **Mandatory** | Graphics Engines | Main Engine (gameplay) + Sub Engine (menu) |
| **Mandatory** | Keypad + IRQ | D-Pad steering, START button interrupt |
| **Mandatory** | Touchscreen | X/Y coordinate detection for UI buttons |
| **Mandatory** | Audio System | BGM (XM tracker) + 2 SFX (WAV) |
| **Optional** | Sprites (OAM) | Dynamic memory allocation for game objects |
| **Optional** | Secondary Storage | High score persistence via libfat (SD card) |

### Dual-Screen Architecture

**Top Screen (Main Engine)**
- BG0: HUD display (score, high score)
- BG1: Scrolling snow slope background
- OAM Sprites: Skier, trees, rocks, snowmen

**Bottom Screen (Sub Engine)**
- BG0: Menu UI and game info
- OAM Sprites: Touch buttons (Play, Pause, Speed Up/Down)

---

## Controls

### D-Pad (Keypad)
| Button | Action |
|--------|--------|
| LEFT / RIGHT | Steer skier |
| UP / DOWN | Change speed |
| START | Pause / Resume |
| A | Start / Restart |

### Touchscreen (Bottom Screen)
| Button | Action |
|--------|--------|
| PLAY | Start new game / Resume |
| PAUSE | Pause current game |
| UP Arrow | Increase speed |
| DOWN Arrow | Decrease speed |

---

## Project Structure

```
Template/
├── arm7/source/         # ARM7 code (audio mixing)
├── arm9/source/         # ARM9 code (main game logic)
│   ├── audio/           # MaxMod audio control
│   ├── game/            # Game state machine, player, obstacles
│   ├── graphics/        # Main & Sub engine rendering
│   ├── input/           # Keypad & touchscreen handling
│   ├── timers/          # Spawn timer management
│   └── utils/           # Storage & utility functions
├── audio/               # BGM (.xm) and SFX (.wav)
├── data/                # Sprites and background graphics
└── build/               # Compiled ROM (Template.nds)
```

---

## Building & Running

### Requirements
- devkitPro with devkitARM
- libnds
- MaxMod (audio library)
- libfat (for SD card access)

### Build Commands
```bash
make clean
make
```

### Running
1. Copy `build/Template.nds` to R4 cartridge SD card
2. Insert R4 cartridge into Nintendo DS
3. Boot and select the game from R4 menu

---

## Game Features

- **4 Speed Levels**: Low, Medium, High, Max
- **Dynamic Difficulty**: Obstacle spawn rate increases every 50 points
- **Persistent High Score**: Automatically saved to SD card
- **Collision Sound Effects**: Different sounds for rock vs tree/snowman
- **Smooth Scrolling**: Continuous vertical scroll simulating descent

---

## Audio

| File | Type | Description |
|------|------|-------------|
| `bgm.xm` | XM Tracker | Background music loop |
| `rock.wav` | WAV | Rock collision sound effect |
| `tree_snowman.wav` | WAV | Tree/Snowman collision sound |

---

## Course Requirements Checklist

### Mandatory Peripherals (Grade 4)
- [x] ARM9 & ARM7 dual processors
- [x] Hardware timer with interrupt
- [x] Main Engine + Sub Engine graphics
- [x] Multiple backgrounds per engine
- [x] Keypad with interrupt
- [x] Touchscreen coordinate detection
- [x] Music + 2 sound effects

### Optional Peripherals (Higher Grades)
- [x] Sprites with dynamic OAM allocation
- [x] Secondary storage (SD card high score)

---

## Authors

Alexandre Yunsoo BERLOCHER
EPFL Bachelor 5th Semester - Embedded Systems Project (EE-310)

**Submission Deadline**: January 12th, 2026

---

## License

Academic project for EPFL EE-310 course.
