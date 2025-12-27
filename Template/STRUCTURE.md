# NDS Nintendo Project: Ski Descent

## Project Description

A fast-paced skiing game for the Nintendo DS. The player controls a skier descending a mountain while avoiding randomly generated obstacles. Collision with an obstacle ends the game immediately.

### Technical Features Used

- Dual DS screens (Main + Sub Engine)
- ARM9/ARM7 dual-processor architecture
- Multiple background engines
- Hardware timers
- Keypad and touchscreen inputs
- Complete audio system (BGM + SFX)

### Optional Features

- Sprite animations (with dynamic memory allocation)
- High score storage (SD card via FAT)
- **No WiFi**

---

## 1. Gameplay Concept

**Objective:** Descend as far as possible without hitting obstacles.

### Core Mechanics

| Feature   | Description                                       |
| --------- | ------------------------------------------------- |
| Scrolling | Continuous vertical scrolling simulating downhill |
| Controls  | Left/Right buttons to steer the skier             |
| Obstacles | Randomly spawned using hardware timer             |
| Game Over | Triggered on collision with any obstacle          |
| Scoring   | Based on distance traveled + obstacles avoided    |

---

## 2. Dual-Screen Architecture

### Top Screen (Main Engine) - Gameplay

| Layer   | Type      | Purpose                          |
| ------- | --------- | -------------------------------- |
| BG0     | Text      | HUD (Score / Distance display)   |
| BG1     | Rotoscale | Scrolling snowy slope background |
| Sprites | OAM       | Skier, Trees, Rocks, Flags       |

### Bottom Screen (Sub Engine) - Menu & Controls

| Layer | Type | Purpose                    |
| ----- | ---- | -------------------------- |
| BG0   | Text | Menu UI and touch buttons  |
| BG1   | Text | Status display (optional)  |

> **Note:** Using different BG types (Text vs Rotoscale) satisfies the requirement for "different background configurations."

### Touchscreen Zones

```text
Bottom Screen (256 x 192 pixels)
┌─────────────────────────────────────────────────────────────┐
│  0                    128                               255 │
│  ┌──────────────────────────────────────────────────────┐   │
│  │                                                      │ 0 │
│  │                     TITLE                            │   │
│  │                  "SKI DESCENT"                       │   │
│  │                                                      │   │
│  │    ┌─────────────────┐      ┌─────────────────┐      │60 │
│  │    │                 │      │                 │      │   │
│  │    │   START/PLAY    │      │    SPEED UP     │      │   │
│  │    │   (88-168)      │      │   (180-240)     │      │   │
│  │    │                 │      │                 │      │   │
│  │    └─────────────────┘      └─────────────────┘      │100│
│  │                                                      │   │
│  │    ┌─────────────────┐      ┌─────────────────┐      │110│
│  │    │                 │      │                 │      │   │
│  │    │     PAUSE       │      │   SPEED DOWN    │      │   │
│  │    │   (88-168)      │      │   (180-240)     │      │   │
│  │    │                 │      │                 │      │   │
│  │    └─────────────────┘      └─────────────────┘      │150│
│  │                                                      │   │
│  │              HIGH SCORE: 0000                        │   │
│  │                                                      │   │
│  └──────────────────────────────────────────────────────┘192│
└─────────────────────────────────────────────────────────────┘
```

| Zone       | X Range | Y Range | Action         |
| ---------- | ------- | ------- | -------------- |
| Start/Play | 88-168  | 60-100  | Start/Resume   |
| Pause      | 88-168  | 110-150 | Pause game     |
| Speed Up   | 180-240 | 60-100  | Increase speed |
| Speed Down | 180-240 | 110-150 | Decrease speed |

#### Touch Detection Code

```c
// Check if touch is within a zone
bool isTouchInZone(int x, int y, int x1, int y1, int x2, int y2) {
    return (x >= x1 && x <= x2 && y >= y1 && y <= y2);
}

// Example usage in input handling
touchPosition touch;
touchRead(&touch);

if (isTouchInZone(touch.px, touch.py, 88, 60, 168, 100)) {
    // START/PLAY pressed
}
```

---

## 3. Git Workflow

```bash
# 1. Sync with latest code
git checkout main
git pull origin main

# 2. Create feature branch
git checkout -b "feature/your-feature-name"

# 3. Work on your code...

# 4. Commit changes
git add .
git commit -m "feat: descriptive message"

# 5. Push to remote
git push origin feature/your-feature-name
```

---

## 4. Development Timeline

### Week 1: Core Architecture & Graphics (Dec 9-14) ✅ COMPLETED

**Goal:** Moving background + sprite on screen

#### Setup (Both Members)

- [x] Set up NDS development environment
- [x] Create Git repository
- [x] Define IPC struct for ARM9/ARM7 communication

#### Member A (Main Engine)

| Task                                                        | Status    |
| ----------------------------------------------------------- | --------- |
| Initialize Main Engine with BG1 (Rotoscale/Tiled) for slope | ✅ Done   |
| Implement scrolling function for slope                      | ✅ Done   |
| Initialize BG0 (Tiled) for HUD                              | ✅ Done   |

#### Member B (Sub Engine & Utils)

| Task                                            | Status    |
| ----------------------------------------------- | --------- |
| Initialize Sub Engine with BG0 (Tiled) for Menu | ✅ Done   |
| Load skier sprite into VRAM                     | ⚠️ Text placeholder (no sprite yet) |
| Set up basic game loop                          | ✅ Done   |

---

### Week 2: Inputs, Logic & Physics (Dec 15-21) ✅ COMPLETED

**Goal:** Playable game (move, collide, game over)

#### Member A (Gameplay Loop)

| Task                                              | Status    |
| ------------------------------------------------- | --------- |
| Implement obstacle spawning logic (Timer-based)   | ✅ Done   |
| Implement collision detection (Skier vs Obstacle) | ✅ Done   |
| Create "Game Over" state logic                    | ✅ Done   |

#### Member B (Inputs & Interrupts)

| Task                                   | Status    |
| -------------------------------------- | --------- |
| Keypad polling for Left/Right movement | ✅ Done   |
| Keypad IRQ for Start/Pause button      | ✅ Done   |
| Touchscreen X/Y coordinate detection   | ✅ Done   |

---

### Week 3: Audio & Optional Features (Dec 22-28) 🔄 IN PROGRESS

**Goal:** Sound system + Grade 5 optional peripheral

#### Member A (Audio)

| Task                                     | Status    |
| ---------------------------------------- | --------- |
| Load 1 music track + 2 SFX (crash, beep) | ⚠️ Code ready, needs audio files |
| ARM7 sound mixer setup                   | ⚠️ Code ready, needs audio files |
| Music loop + event-triggered SFX         | ⚠️ Code ready, needs audio files |

#### Member B (Secondary Storage)

| Task                                | Status    |
| ----------------------------------- | --------- |
| Implement libfat for SD card access | ✅ Done   |
| `saveHighScore(int score)` function | ✅ Done   |
| `loadHighScore()` function          | ✅ Done   |

---

### Week 4: Polish & Documentation (Dec 29 - Jan 4) 📋 TODO

**Goal:** Complete game cycle + submission preparation

#### Both Members

| Task                                            | Status    |
| ----------------------------------------------- | --------- |
| Complete game cycle: Start -> Play -> Game Over | ✅ Done   |
| Bug check: Reset score, timers, position        | 🔄 Testing needed |
| Add function comments                           | ✅ Done   |
| Create "How to Play" documentation              | ❌ Pending |
| Prepare presentation slides (Moodle template)   | ❌ Pending |
| Document peripheral usage justifications        | ❌ Pending |

---

### Week 5: Buffer Week (Jan 5-11)

**Goal:** Code freeze + presentation practice

#### Code Review

- Member A explains Graphics code to Member B
- Member B explains Storage/Interrupts to Member A
- *Critical for individual grading*

#### Final Steps

| Task              | Description                                |
| ----------------- | ------------------------------------------ |
| Mock Presentation | 5-min presentation + 5-min demo practice   |
| Final Package     | Zip: Source + Binary + Presentation + Docs |

---

## 5. Project Structure

```text
Template/
├── Makefile
├── STRUCTURE.md
├── INSTRUCTIONS.md
│
├── audio/
│   ├── music/          # .mod, .xm, .s3m, .it files
│   └── sfx/            # .wav files
│
├── data/
│   ├── backgrounds/    # slope.png, hud.png, menu.png + .grit
│   └── sprites/        # skier.png, tree.png, rock.png + .grit
│
├── source/
│   ├── main.c          # Entry point
│   ├── audio/          # audio.h, audio.c
│   ├── game/           # game.h/c, player.h/c, obstacle.h/c
│   ├── graphics/       # graphics_main.h/c, graphic_sub.h/c
│   ├── input/          # input.h, input.c
│   ├── timers/         # timers.h, timers.c
│   └── utils/          # utils.h/c, storage.h/c
│
└── build/              # Compiled output (soundbank.h generated here)
```

---

## 6. Technical Setup Guide

### 6.1 Audio System (MaxMod / libmm9)

MaxMod is a music and sound effect library for NDS. 
ARM7 handles audio mixing while ARM9 sends playback commands.

#### Makefile Configuration

```makefile
# Library linking (already configured)
LIBS := -lfat -lnds9 -lmm9 -lm

# Audio directory
AUDIO := audio

# Supported formats (auto-detected by Makefile)
# Music: .mod, .xm, .s3m, .it
# SFX:   .wav
```

#### File Placement

```text
audio/
├── music/
│   └── game_music.mod    # Background music (tracker format)
└── sfx/
    ├── crash.wav         # Collision sound effect
    └── beep.wav          # Menu/UI sound effect
```

#### Build Process

The Makefile automatically:

1. Detects audio files in `audio/music/` and `audio/sfx/`
2. Runs `mmutil` to create `soundbank.bin` and `soundbank.h`
3. Generates module/effect IDs (e.g., `MOD_GAME_MUSIC`, `SFX_CRASH`)

#### Code Usage

```c
// In audio.h
#include <maxmod9.h>

// In audio.c
#include "soundbank.h"      // Contains MOD_*, SFX_* defines
#include "soundbank_bin.h"  // Contains binary soundbank data

void audio_init(void) {
    // Initialize MaxMod with soundbank
    mmInitDefaultMem((mm_addr)soundbank_bin);
}

void audio_playMusic(void) {
    // Play music in loop mode
    mmStart(MOD_GAME_MUSIC, MM_PLAY_LOOP);
}

void audio_stopMusic(void) {
    mmStop();
}

void audio_playSfxCrash(void) {
    // Play one-shot sound effect
    mmEffect(SFX_CRASH);
}
```

#### Naming Convention

| File Name        | Generated Define   |
| ---------------- | ------------------ |
| `game_music.mod` | `MOD_GAME_MUSIC`   |
| `crash.wav`      | `SFX_CRASH`        |
| `beep.wav`       | `SFX_BEEP`         |

> **Note:** File names are converted to UPPERCASE with underscores. Prefix is `MOD_` for music, `SFX_` for sound effects.

---

### 6.2 Secondary Storage (libfat / FAT Filesystem)

libfat enables file read/write on the NDS SD card using standard C file I/O.

#### Makefile Setup

```makefile
# Library linking order (fat MUST come first)
LIBS := -lfat -lnds9 -lmm9 -lm
```

> **Important:** `-lfat` must be at the beginning of LIBS!

#### Header Include

```c
#include <fat.h>      // FAT filesystem functions
#include <stdio.h>    // Standard file I/O (fopen, fread, fwrite, fclose)
```

#### Initialization

```c
#include <fat.h>
#include <stdbool.h>

static bool fatInitialized = false;

bool storage_init(void) {
    // Initialize FAT filesystem
    // fatInitDefault() auto-detects and mounts the SD card
    if (fatInitDefault()) {
        fatInitialized = true;
        return true;
    }
    return false;
}
```

> **When to call:** Once at program startup, before any file operations.

#### File Operations

```c
#define HIGHSCORE_FILE "/ski_descent_highscore.dat"

// Load high score from SD card
int storage_loadHighScore(void) {
    if (!fatInitialized) return 0;

    FILE* file = fopen(HIGHSCORE_FILE, "rb");
    if (file == NULL) return 0;  // File doesn't exist

    int highScore = 0;
    fread(&highScore, sizeof(int), 1, file);
    fclose(file);

    return highScore;
}

// Save high score to SD card
bool storage_saveHighScore(int score) {
    if (!fatInitialized) return false;

    // Only save if higher than current
    int current = storage_loadHighScore();
    if (score <= current) return true;

    FILE* file = fopen(HIGHSCORE_FILE, "wb");
    if (file == NULL) return false;

    fwrite(&score, sizeof(int), 1, file);
    fclose(file);

    return true;
}
```

#### File Path Rules

| Path Format  | Example                  | Description     |
| ------------ | ------------------------ | --------------- |
| Absolute     | `/highscore.dat`         | Root of SD card |
| Subdirectory | `/data/saves/score.dat`  | Nested folder   |

> **Note:** Always use forward slashes `/` for paths, not backslashes.

#### Error Handling

```c
// Check if storage is available before using
if (storage_isAvailable()) {
    int score = storage_loadHighScore();
    // Display high score
} else {
    // SD card not available, skip high score feature
}
```

---

### 6.3 Sprites (Dynamic Memory Allocation)

For the optional Sprites requirement, use OAM dynamic allocation to avoid memory leaks.

#### Allocation

```c
#include <nds.h>

// Allocate sprite graphics memory
u16* gfx = oamAllocateGfx(&oamMain, SpriteSize_32x32, SpriteColorFormat_256Color);

// Copy sprite data to allocated memory
dmaCopy(skierTiles, gfx, skierTilesLen);
```

#### Deallocation

```c
// Free sprite graphics when no longer needed
oamFreeGfx(&oamMain, gfx);
```

> **Important:** Always call `oamFreeGfx()` when removing sprites to prevent memory leaks!

---

## 7. Initialization Sequence

Recommended order in `main.c`:

```c
int main(void) {
    // 1. Basic system init
    irqInit();
    irqEnable(IRQ_VBLANK);

    // 2. Initialize FAT (optional, for high scores)
    bool storageAvailable = storage_init();

    // 3. Initialize graphics
    graphics_main_init();  // Main engine (gameplay)
    graphics_sub_init();   // Sub engine (menu)

    // 4. Initialize audio
    audio_init();

    // 5. Initialize input
    input_init();

    // 6. Initialize game state
    game_init();

    // 7. Load high score if available
    if (storageAvailable) {
        game_setHighScore(storage_loadHighScore());
    }

    // 8. Main loop
    while (1) {
        swiWaitForVBlank();
        game_update();
        game_render();
    }

    return 0;
}
```

---

## 8. Peripheral Justification (For Presentation)

| Peripheral     | Library/API    | Justification                                        |
| -------------- | -------------- | ---------------------------------------------------- |
| ARM9           | libnds         | Game logic, graphics rendering, input handling       |
| ARM7           | default ARM7   | Audio mixing via MaxMod                              |
| Hardware Timer | libnds         | Consistent obstacle spawn timing (frame-independent) |
| Keypad IRQ     | libnds         | Immediate pause precision without polling delay      |
| Touchscreen    | libnds         | Intuitive menu navigation with X/Y detection         |
| Main Engine    | libnds         | Gameplay display with Rotoscale BG + Sprites         |
| Sub Engine     | libnds         | Menu/HUD display with Text BG                        |
| Audio          | MaxMod (mm9)   | Simultaneous BGM loop + SFX playback                 |
| SD Storage     | libfat         | Persistent high score across sessions (Optional)     |
| Sprites        | OAM + dmaCopy  | Dynamic allocation for obstacle/player graphics      |

---



Run `Template.nds` in an emulator (DeSmuME, melonDS) or on real hardware with a flashcart.

---

## 9. Current Implementation Status (Week 2 End)

### Completed Features

| Feature | Files | Description |
| ------- | ----- | ----------- |
| Game State Machine | `game.c/h` | STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_GAME_OVER |
| Player Movement | `player.c/h` | Left/Right movement with screen boundary checks |
| Obstacle System | `obstacle.c/h` | Random spawning, AABB collision detection, pooled management |
| Main Engine Graphics | `graphics_main.c/h` | BG0 (HUD) + BG1 (slope), console-based rendering |
| Sub Engine Graphics | `graphic_sub.c/h` | Menu UI, state-based display |
| Input System | `input.c/h` | Keypad polling + IRQ (START), touchscreen zones |
| Timer System | `timers.c/h` | Frame-based spawn timer (software) |
| Storage System | `storage.c/h` | FAT filesystem for high score persistence |
| Audio Framework | `audio.c/h` | MaxMod integration ready |

### Incomplete / Needs Work

| Feature | Issue | Priority |
| ------- | ----- | -------- |
| Audio Files | No .mod/.wav files in audio/ folder | **HIGH** (Mandatory) |
| Sprite Graphics | Using text characters instead of OAM sprites | Medium |
| Background Tiles | No actual tile graphics loaded | Medium |
| Hardware Timer | Using software counter instead of TIMER0 IRQ | Low |
| High Score Integration | storage functions not called from game | Medium |

### Not Started

| Feature | Description |
| ------- | ----------- |
| Presentation Slides | Moodle template not prepared |
| How to Play Doc | User instructions not written |

---

## 10. Mandatory Peripheral Checklist

| # | Peripheral | Status | Implementation |
| - | ---------- | ------ | -------------- |
| 1 | ARM Processors | Done | ARM9: game logic, graphics, input. ARM7: default (audio ready) |
| 2 | Timers | Partial | Using software frame counter. Need hardware TIMER0 for full marks |
| 3 | Graphics Engines | Done | Main: BG0+BG1, Sub: BG0 |
| 4 | Keypad + IRQ | Done | LEFT/RIGHT polling, START IRQ for pause |
| 5 | Touchscreen | Done | X/Y detection for menu buttons |
| 6 | Sound | Missing | Code ready but no audio files |

### Optional Peripherals

| # | Peripheral | Status | Implementation |
| - | ---------- | ------ | -------------- |
| 7 | Secondary Storage | Done | libfat high score save/load |
| 8 | WiFi | N/A | Not planned |
| 9 | Sprites | Missing | Using text characters (need OAM sprites) |

---

## 11. Next Steps (Priority Order)

1. **[CRITICAL] Add Audio Files**
   - Add `.mod` or `.xm` file to `audio/music/`
   - Add crash.wav and beep.wav to `audio/sfx/`
   - Uncomment `#define AUDIO_ENABLED` in audio.c
   - Call `audio_playMusic()` when game starts
   - Call `audio_playSfxCrash()` on collision

2. **[HIGH] Integrate Storage**
   - Call `storage_init()` in main.c
   - Load high score on startup
   - Save high score on game over

3. **[MEDIUM] Add Sprite Graphics**
   - Create skier.png, tree.png, rock.png (16x16)
   - Add .grit files for conversion
   - Implement OAM allocation in graphics_main.c

4. **[LOW] Hardware Timer**
   - Replace frame counter with TIMER0 IRQ
   - Use `timerStart()` and IRQ handler
