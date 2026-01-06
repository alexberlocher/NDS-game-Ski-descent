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
| Obstacles | Randomly spawned using timer                      |
| Game Over | Triggered on collision with any obstacle          |
| Scoring   | Based on distance traveled                        |

---

## 2. Dual-Screen Architecture

### Top Screen (Main Engine) - Gameplay

| Layer   | Type      | Purpose                          |
| ------- | --------- | -------------------------------- |
| BG0     | Text      | HUD (Score / Distance display)   |
| BG1     | Text      | Scrolling background placeholder |
| Sprites | OAM       | Skier, Trees, Rocks, Snowmen     |

### Bottom Screen (Sub Engine) - Menu & Controls

| Layer   | Type    | Purpose                          |
| ------- | ------- | -------------------------------- |
| BG0     | Text    | Menu UI text                     |
| Sprites | OAM     | Touch buttons (PNG-based)        |

### Touchscreen Zones

```text
Bottom Screen (256 x 192 pixels)
+----------------------------------------------------------+
|     ======================                               |
|     ||  SKI DESCENT    ||                                |
|     ======================                               |
|         Press PLAY                                       |
|                                        +--------+        |
|                                        |   UP   | <- Speed Up
|     +--------+                         +--------+        |
|     | PLAY / |  <- Same position                         |
|     | PAUSE  |     for both           Speed: Medium      |
|     +--------+                                           |
|                                        +--------+        |
|                                        |  DOWN  | <- Speed Down
|                                        +--------+        |
|   LEFT/RIGHT: Steer                                      |
|                                                          |
|   Best: 0                                                |
+----------------------------------------------------------+
```

| Zone           | X Range  | Y Range  | Action              |
| -------------- | -------- | -------- | ------------------- |
| Play/Pause     | 32-64    | 80-112   | Start/Pause/Resume  |
| Speed Up       | 192-224  | 60-92    | Increase speed      |
| Speed Down     | 192-224  | 120-152  | Decrease speed      |

**Speed Levels:** Low (1) / Medium (2) / High (3) / Max (4)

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

### Week 1: Core Architecture & Graphics (Dec 9-14) COMPLETED

**Goal:** Moving background + sprite on screen

#### Setup (Both Members)

- [x] Set up NDS development environment
- [x] Create Git repository
- [x] Define IPC struct for ARM9/ARM7 communication

#### Member A (Main Engine)

| Task                                                        | Status    |
| ----------------------------------------------------------- | --------- |
| Initialize Main Engine with BG0 + BG1                       | Done      |
| Implement scrolling function for slope                      | Done      |
| Initialize HUD display                                      | Done      |

#### Member B (Sub Engine & Utils)

| Task                                            | Status    |
| ----------------------------------------------- | --------- |
| Initialize Sub Engine with BG0 for Menu         | Done      |
| Load skier sprite into VRAM                     | Done      |
| Set up basic game loop                          | Done      |

---

### Week 2: Inputs, Logic & Physics (Dec 15-21) COMPLETED

**Goal:** Playable game (move, collide, game over)

#### Member A (Gameplay Loop)

| Task                                              | Status    |
| ------------------------------------------------- | --------- |
| Implement obstacle spawning logic (Timer-based)   | Done      |
| Implement collision detection (Skier vs Obstacle) | Done      |
| Create "Game Over" state logic                    | Done      |

#### Member B (Inputs & Interrupts)

| Task                                   | Status    |
| -------------------------------------- | --------- |
| Keypad polling for Left/Right movement | Done      |
| Keypad IRQ for Start/Pause button      | Done      |
| Touchscreen X/Y coordinate detection   | Done      |

---

### Week 3: Audio & Optional Features (Dec 22-28) COMPLETED

**Goal:** Sound system + Grade 5 optional peripheral

#### Member A (Audio)

| Task                                     | Status    |
| ---------------------------------------- | --------- |
| Load 1 music track + 2 SFX               | Done      |
| ARM7 sound mixer setup                   | Done      |
| Music loop + event-triggered SFX         | Done      |

#### Member B (Secondary Storage)

| Task                                | Status    |
| ----------------------------------- | --------- |
| Implement libfat for SD card access | Done      |
| `saveHighScore(int score)` function | Done      |
| `loadHighScore()` function          | Done      |

---

### Week 4: Polish & Documentation (Dec 29 - Jan 4) ✅ COMPLETED

**Goal:** Complete game cycle + submission preparation

#### Both Members

| Task                                            | Status       |
| ----------------------------------------------- | ------------ |
| Complete game cycle: Start -> Play -> Game Over | ✅ Done      |
| Bug check: Reset score, timers, position        | ✅ Done      |
| Implement PNG touch buttons                     | ✅ Done      |
| Enable storage integration                      | ✅ Done      |
| Add speed control functionality                 | ✅ Done      |
| Fix Audio System (FIFO issue resolved)          | ✅ Done      |
| Create "How to Play" documentation              | ✅ Done      |
| Prepare presentation slides                     | Pending      |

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
├── INSTUCTIONS.md
│
├── arm7/
│   └── source/
│       └── main.c             # ARM7 entry point (audio mixing via MaxMod)
│
├── audio/
│   ├── bgm.xm                 # Background music (XM tracker format)
│   ├── rock.wav               # Rock collision SFX
│   └── tree_snowman.wav       # Tree/Snowman collision SFX
│
├── data/
│   ├── skier.png + .grit      # Player sprite (16x16)
│   ├── tree.png + .grit       # Tree obstacle sprite
│   ├── rock.png + .grit       # Rock obstacle sprite
│   ├── snowman.png + .grit    # Snowman obstacle sprite
│   ├── btn_play.png + .grit   # Play button sprite (32x32)
│   ├── btn_pause.png + .grit  # Pause button sprite (32x32)
│   ├── btn_up.png + .grit     # Speed up button sprite (32x32)
│   ├── btn_down.png + .grit   # Speed down button sprite (32x32)
│   ├── hud.grit               # HUD background config
│   ├── menu.grit              # Menu background config
│   └── slope.grit             # Slope background config
│
├── source/                    # ARM9 source code
│   ├── main.c                 # ARM9 entry point
│   ├── audio/
│   │   ├── audio.h
│   │   └── audio.c            # MaxMod audio control
│   ├── game/
│   │   ├── game.h/c           # Game state machine
│   │   ├── player.h/c         # Player movement
│   │   └── obstacle.h/c       # Obstacle spawning/collision
│   ├── graphics/
│   │   ├── graphics_main.h/c  # Top screen (gameplay)
│   │   └── graphic_sub.h/c    # Bottom screen (menu/buttons)
│   ├── input/
│   │   ├── input.h
│   │   └── input.c            # Keypad + touchscreen handling
│   ├── timers/
│   │   ├── timers.h
│   │   └── timers.c           # Spawn timer management
│   └── utils/
│       ├── storage.h/c        # High score save/load (libfat)
│       └── utils.h/c          # Utility functions
│
└── build/                     # Compiled output
    ├── Template.nds           # Final ROM file
    ├── soundbank.h            # Generated audio defines
    └── *.h                    # Generated sprite/bg data
```

---

## 6. Current Implementation Status

### Completed Features

| Feature | Files | Description |
| ------- | ----- | ----------- |
| Game State Machine | `game.c/h` | STATE_MENU, STATE_PLAYING, STATE_PAUSED, STATE_GAME_OVER |
| Player Movement | `player.c/h` | Left/Right movement with screen boundary checks |
| Obstacle System | `obstacle.c/h` | Random spawning, AABB collision detection, pooled management |
| Main Engine Graphics | `graphics_main.c/h` | BG0 (HUD) + BG1 (scroll), OAM hardware sprites |
| Sub Engine Graphics | `graphic_sub.c/h` | Menu UI, state-based display |
| Input System | `input.c/h` | Keypad polling + IRQ (START), touchscreen detection |
| Timer System | `timers.c/h` | Frame-based spawn timer |
| Storage System | `storage.c/h` | FAT filesystem for high score persistence |
| Audio System | `audio.c/h` | MaxMod BGM + 2 SFX (rock, tree_snowman) |
| Hardware Sprites | `graphics_main.c` | OAM dynamic allocation for skier, tree, rock, snowman |

### In Progress / Pending

| Feature | Status | Priority |
| ------- | ------ | -------- |
| PNG Touch Buttons | ✅ Done | - |
| Storage Integration | ✅ Done | - |
| Speed Control (Low/Medium/High/Max) | ✅ Done | - |
| High Score Display | ✅ Done | - |
| Audio System (MaxMod) | ✅ Done | - |
| Presentation Slides | Pending | HIGH |
| Code Review | Pending | HIGH |

---

## 7. Mandatory Peripheral Checklist

| # | Peripheral | Status | Implementation |
| - | ---------- | ------ | -------------- |
| 1 | ARM Processors | Done | ARM9: game logic, graphics, input. ARM7: audio mixing |
| 2 | Timers | Done | Software frame counter (hardware IRQ prepared) |
| 3 | Graphics Engines | Done | Main: BG0+BG1+OAM, Sub: BG0 |
| 4 | Keypad + IRQ | Done | LEFT/RIGHT polling, START IRQ for pause |
| 5 | Touchscreen | Done | X/Y detection for menu buttons |
| 6 | Sound | Done | MaxMod: bgm.xm + rock.wav + tree_snowman.wav |

### Optional Peripherals

| # | Peripheral | Status | Implementation |
| - | ---------- | ------ | -------------- |
| 7 | Secondary Storage | Done | libfat high score save/load |
| 8 | WiFi | N/A | Not planned |
| 9 | Sprites | Done | OAM dynamic allocation for all game objects |

---

## 8. Peripheral Justification (For Presentation)

| Peripheral     | Library/API    | Justification                                        |
| -------------- | -------------- | ---------------------------------------------------- |
| ARM9           | libnds         | Game logic, graphics rendering, input handling       |
| ARM7           | default ARM7   | Audio mixing via MaxMod                              |
| Hardware Timer | libnds         | Consistent obstacle spawn timing (frame-independent) |
| Keypad IRQ     | libnds         | Immediate pause precision without polling delay      |
| Touchscreen    | libnds         | Intuitive menu navigation with X/Y detection         |
| Main Engine    | libnds         | Gameplay display with Text BG + OAM Sprites          |
| Sub Engine     | libnds         | Menu/HUD display with Text BG + Button Sprites       |
| Audio          | MaxMod (mm9)   | Simultaneous BGM loop + SFX playback                 |
| SD Storage     | libfat         | Persistent high score across sessions                |
| Sprites        | OAM + dmaCopy  | Dynamic allocation for all game graphics             |

---

## 9. Audio Files

| File | Type | Usage |
| ---- | ---- | ----- |
| `bgm.xm` | XM Tracker | Background music, loops during gameplay |
| `rock.wav` | WAV | Plays on collision with rock |
| `tree_snowman.wav` | WAV | Plays on collision with tree or snowman |

---

## 10. Next Steps (Priority Order)

1. **[HIGH] Prepare Presentation**
   - Create slides
   - 5-min presentation + 5-min demo
   - Practice explaining code

2. **[HIGH] Code Review**
   - Member A explains Graphics code to Member B
   - Member B explains Storage/Interrupts to Member A
   - Critical for individual grading

---

## 11. Controls Summary

### Keypad Controls

| Key | Action |
| --- | ------ |
| LEFT/RIGHT | Steer skier |
| UP/DOWN | Change speed |
| START | Pause/Resume |
| A | Start/Restart |

### Touchscreen Buttons

| Button | Action |
| ------ | ------ |
| Play/Pause | Start, Pause, Resume, or Restart |
| Speed Up | Increase speed (Low -> Medium -> High -> Max) |
| Speed Down | Decrease speed (Max -> High -> Medium -> Low) |
