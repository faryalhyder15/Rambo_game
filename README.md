# 🎮 Rambo Tank Shooter Game (C++)

A **console-based 2D shooting game** built in **C++**, where the player controls a character to destroy enemy tanks, avoid obstacles, and survive as long as possible.

---

## 🚀 Features

### 🎯 Gameplay

* Control a player (`$`) character
* Shoot bullets (`o`) to destroy enemy tanks (`#`)
* Avoid:

  * Tank bullets (`!`)
  * Falling obstacles (`-`)
  * Crates (`+`)
* Multiple levels with increasing difficulty

---

### 🧠 Game Mechanics

* Real-time movement using keyboard input
* Collision detection system
* Dynamic obstacle generation
* Enemy AI (tank movement + firing)
* Distance-based progression system
* Score and lives tracking

---

## 🎮 Controls

| Key      | Action     |
| -------- | ---------- |
| ↑ Arrow  | Move Up    |
| ↓ Arrow  | Move Down  |
| → Arrow  | Move Right |
| ← Arrow  | Move Left  |
| Spacebar | Jump       |
| S        | Shoot      |

---

## 🧩 Game Elements

| Symbol | Meaning        |
| ------ | -------------- |
| `$`    | Player         |
| `#`    | Enemy Tank     |
| `o`    | Player Bullet  |
| `!`    | Enemy Bullet   |
| `-`    | Obstacle       |
| `+`    | Crate (Danger) |
| `*`    | Boundary Walls |

---

## 🛠️ Technologies Used

* **C++**
* `<Windows.h>` (for delay & system functions)
* `<conio.h>` (for keyboard input)
* File handling (`fstream`) for high score

---

## 📂 File Structure

```id="a8x9pl"
JohnRambo.cpp          # Game source code
top_scores.txt     # Stores highest score
```

---

## ⚙️ How to Run

### Step 1: Compile

```bash id="3n8k2q"
g++ main.cpp -o game
```

### Step 2: Run

```bash id="2l9d1x"
./game
```

> ⚠️ Works best on **Windows (because of conio.h & Windows.h)**

---

## 🕹️ Game Flow

1. Game starts with **Stage 1**
2. Player destroys tanks and survives obstacles
3. After reaching:

   * Distance > 5000 OR
   * Tanks destroyed > 4
     ➝ Moves to **Level 2**
4. Increased difficulty in Level 2
5. Win condition:

   * Destroy enough tanks (score > 8)
6. Lose condition:

   * Lives reach 0

---

## 🏆 Scoring System

* Destroy tanks → Increase score
* Score resets after 4 hits → increases level score
* Distance increases over time
* High score saved in file

---

## 💾 High Score System

* Stored in `highscore.txt`
* Automatically updated if new score is higher
* Displayed at game start

---

## 🎯 Learning Outcomes

* Game development using **C++**
* Real-time keyboard handling
* 2D array-based game grid
* Collision detection logic
* File handling (read/write)
* Basic AI behavior

---

## 📌 Future Improvements

* Add sound effects 🎵
* Add health packs ❤️
* Smooth animation (frame control)
* Better UI (colors, menus)
* Multiplayer mode 👥

---

## 👩‍💻 Author

**Faryal Hyder**

* Create **flowchart / algorithm explanation**
* Or help you prepare **viva questions + answers**
