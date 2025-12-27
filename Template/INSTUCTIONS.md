# EE-310 – Systèmes Embarqués Microprogrammés

## Final NDS Project Preparation Requirements and Submission Guidelines

---

## I/O Peripherals Requirements

All components from **1 to 6 are mandatory** to attend the oral exam and pass the course. Optional peripherals (7-9) can improve your grade towards the maximum (6).

> **Note:** To consider the use of a peripheral valid, you must comply with the detailed instructions. For example, only using one background per engine will be considered incomplete.

---

### Mandatory Peripherals (1-6)

#### 1. ARM Processors

Both ARM processors must be used:

| Processor | Requirement                                                        |
| --------- | ------------------------------------------------------------------ |
| ARM9      | Describe what you use it for (e.g., which peripherals it controls) |
| ARM7      | Describe what you use it for (e.g., which peripherals it controls) |

#### 2. Timers and Associated Interrupts

- At least one timer and its associated interrupt must be used and correctly configured

#### 3. Graphics Engines

- Both the main engine and sub engine must be used during the complete project
- More than one background must be used on both engines
- Different types of background configurations must be used (not necessarily in the same engine)

#### 4. Keypad

- At least one key or the touchpad keys must be used in the project
- At least one key interrupt must be used to consider this part completely done

#### 5. Touchscreen

- The exact touch position should be detected and used to change the project behavior

#### 6. Sound

- Music must be used (at least one piece of music)
- Sound effects must be included (at least two different effects)

---

### Optional Peripherals (7-9)

#### 7. Secondary Storage (Optional)

- At least one value needs to be stored and retrieved by the NDS during the operation of the project

#### 8. WiFi (Optional)

- At least two NDS should be exchanging UDP messages

#### 9. Sprites (Optional)

- At least one sprite needs to be used in the project
- Must correctly use the dynamic memory allocation part (no memory leaks)

---

## Code Quality Requirements

- Well-structured and well-commented code
- Meaningful description of the functionality of each function and variable
- Poorly commented code that is hard to read can negatively impact your grade
- Instructions on how to start and play the game must be provided

## Git Requirement

Git usage is **mandatory**. This will help you:

- Prove that both members of the team contributed
- Have a working version in case your final submission accidentally includes bugs

---

## Grading Criteria

### Minimum Passing Grade (4)

Fully implement peripherals **1-6**

### Higher Grade Requirements

| Requirement          | Description                                                                             |
| -------------------- | --------------------------------------------------------------------------------------- |
| Optional Peripherals | Implement at least one (7-9). **All three required for grade 6**                        |
| Complete Game        | Start/restart options + scoring. No bugs (memory leaks, logic errors, freezing)         |
| Oral Understanding   | Correctly answer questions about NDS graphics and peripherals                           |

### Individual Grading Warning

> Both members must know **all parts of the code**. If a member cannot explain part of the code, corresponding points will be deducted from their individual grade.

---

## Submission

### Deadline

**Monday, January 12th, 2026 at 23:55**

### Required Files

| #   | Item                                                   |
| --- | ------------------------------------------------------ |
| 1   | Complete project (uncompiled, with final NDS binary)   |
| 2   | Presentation (using the Moodle template)               |
| 3   | Instructions on how to play the game                   |

> Only **one member** should submit on behalf of both. Missing any element = grade deduction for both members.

### Presentation Template

Available on Moodle: [Template Link](https://moodle.epfl.ch/pluginfile.php/2802480/mod_resource/content/5/TemplateProjectNDSpresentation.pptx)

---

## Final Oral Exam Format

| Part | Duration | Description                                       |
| ---- | -------- | ------------------------------------------------- |
| 1    | 5 min    | Presentation                                      |
| 2    | 5 min    | Demo (proctor plays the game, assesses bugs)      |
| 3    | 10 min   | Questions from professor and TAs                  |

> **Important:** Keep the presentation concise. If you go over time, you will be stopped to leave time for demo and questions.
