NDS Nintendo project : Ski Descent


Description : 

The project consists of developing a fast-paced skiing game on the Nintendo DS. The player controls a skier descending a mountain while avoiding randomly generated obstacles. If the skier hits an obstacle, the game ends immediately. The project fully uses both DS screens, the ARM9/ARM7 dual-processor architecture, multiple background engines, hardware timers, keypad and touchscreen inputs, and a complete audio system (background music + sound effects).

1. Gameplay Concept
    The player’s objective is to descend as far as possible without colliding with obstacles.
    
    The gameplay loop includes:
    - Continuous vertical scrolling that simulates skiing downhill.
    - Physical buttons (Left/Right) used to steer the skier.
    - Random obstacle spawning based on a timer.
    - Game Over when the player hits an obstacle
    - Score system based on distance travelled and obstacles avoided.

2. Dual-Screen Architecture
    Top Screen (Main Engine) – Gameplay
    This screen displays:
    - The skier sprite.
    - Obstacles (trees, rocks, flags).
    - A scrolling background representing the slope.
    - The score and gameplay


Bottom Screen (Sub Engine) – Menu & Game Options
    The bottom screen behaves as a control dashboard:
    - Start / Pause the game.
    - Change the descent speed via touchscreen buttons.
    - Switch to alternative game modes (e.g., “Fast Mode” or “Slow Mode”).
    - Visual indicators for difficulty and game state.

    Touchscreen interaction is fully position-aware: each UI element corresponds to a defined X/Y zone.

For optional : Sprite + Storage(high score)
no wifi 


Git Workflow : 

# 1. Starting a new feature: Make sure you have latest code
git checkout main
git pull origin main

# 2. Check which branch you're on
git branch

# Create new feature branch
git checkout -b “feature/your-feature-name”

# 3. Coding stage…….

# 4. Save your work
git add .
git commit -m "feat: descriptive message"

# Push to remote (backup + share with partner)

git push origin [branch name]





Time line plan : 

Week 1: Core Architecture & Graphics (Dec 9 – Dec 14)Goal: Have a moving background and a sprite on the screen.Setup (Both):Set up the NDS development environment.Create the Git repo.Define the struct for communication between ARM9 and ARM7 (IPC).

    Member A (Main Engine):Initialize Main Engine with BG1 (Rotoscale or Tiled) for the snowy slope444. Implement the scrolling function for the slope.Initialize BG0 (Tiled) for the HUD (Score/Distance).

    Member B (Sub Engine & Utils):Initialize Sub Engine with BG0 (Tiled) for the Menu UI5.Load the "Skier" sprite into VRAM (Static allocation is fine for now).Set up the basic Game Loop (While(1)).

Week 2: Inputs, Logic & Physics (Dec 15 – Dec 21)Goal: The game is playable (move, hit obstacle, game over).

    Member A (Gameplay Loop):Implement Obstacle spawning logic (using Timers for randomness)6.Implement Collision Detection (Skier rect vs. Obstacle rect).Mandatory: Create the "Game Over" state logic (freezing the game, showing final score).

    Member B (Inputs & Interrupts):Keypad: Implement standard polling for Left/Right movement.Mandatory: Implement a Keypad Interrupt (IRQ) for the "Start/Pause" button7.Touchscreen: Implement the code to read specific (X, Y) coordinates to detect "Speed Up" or "Menu" presses on the bottom screen8.

Week 3: The "Grade 5" Push & Audio (Dec 22 – Dec 28)Goal: Implement the Optional Peripheral and Sound.Member A (Audio):

    Mandatory: Load 1 music track and 2 SFX (crash, beep)9.Set up the ARM7 sound mixer to play music on loop and inject SFX on events.

    Member B (Secondary Storage - The Grade 5 Booster):Optional Requirement: Implement libfat (or equivalent) to read/write to the SD card.Create a function saveHighScore(int score): Checks if the file exists, reads the old high score, compares, and overwrites if the new score is higher10.Create a function loadHighScore(): Reads the value on startup to display on the menu.


Week 4: Polish, Cycle & Documentation (Dec 29 – Jan 4)Goal: 
Ensure the "Complete Game" cycle and prepare submission. Both Members (The "Complete Game" Check): Mandatory: Ensure the game can go Start $\rightarrow$ Play $\rightarrow$ Game Over $\rightarrow$ Restart without crashing
11.Bug Check: Verify that restarting resets the score, timers, and skier position correctly
12.Documentation:Add comments to all functions explaining what they do and why
13.Create the "How to Play" text file14.
Presentation:Create the slides using the official Moodle template15151515.Prepare the justification for why you used specific peripherals (e.g., "We used Keypad IRQ for immediate pausing precision")16.Phase 5: The Buffer Week (Jan 5 – Jan 11)Goal: Code Freeze and Practice. If you hit your Jan 5th deadline, use this week to: Code Review: 

Member A explains the Graphics code line-by-line to Member B. Member B explains the Storage/Interrupts to Member A. This is crucial to avoid losing individual points17. 

Mock Exam: Run through the 5-minute presentation and 5-minute demo to ensure you don't go over time18181818.Final Zip: Compress the Uncompiled Source + Binary + Presentation + Instructions into one file19.















Template/
├── .gitignore
├── Makefile
├── STRUCTURE.md
├── INSTUCTIONS.md
├── audio/
│   ├── music/README.md
│   └── sfx/README.md
├── data/
│   ├── backgrounds/  (slope.grit, hud.grit, menu.grit)
│   └── sprites/      (skier.grit, tree.grit, rock.grit, flag.grit)
├── source/
│   ├── main.c
│   ├── audio/        (audio.h, audio.c)
│   ├── game/         (game.h/c, player.h/c, obstacle.h/c)
│   ├── graphics/     (graphics_main.h/c, graphic_sub.h/c)
│   ├── input/        (input.h, input.c)
│   ├── timers/       (timers.h, timers.c)
│   └── utils/        (utils.h/c, storage.h/c)
└── build/