# 🎮 Console Shooter Game

A classic **arcade-style shooting game** built in C++ with cross-platform support. Navigate your spaceship, destroy enemies, and rack up points in this retro console adventure!



## ✨ Features

- 🚀 **Smooth Gameplay** - Responsive controls with real-time movement
- 🎯 **Enemy AI** - Enemies with dynamic movement patterns
- 💥 **Shooting Mechanics** - Fire projectiles to destroy enemies
- 📊 **Score System** - Track your progress with real-time scoring
- 🎨 **Color-Coded Graphics** - ANSI color support for enhanced visuals
- 🏆 **Win Condition** - Reach 100 points to victory!
- 🖥️ **Cross-Platform** - Works on Windows, Linux, and macOS
- ⌨️ **Intuitive Controls** - Arrow keys for movement, Space to fire

## 🎮 Gameplay Preview

```
    ███████╗██╗  ██╗ ██████╗  ██████╗ ████████╗███████╗██████╗ 
    ██╔════╝██║  ██║██╔═══██╗██╔═══██╗╚══██╔══╝██╔════╝██╔══██╗
    ███████╗███████║██║   ██║██║   ██║   ██║   █████╗  ██████╔╝
    ╚════██║██╔══██║██║   ██║██║   ██║   ██║   ██╔══╝  ██╔══██╗
    ███████║██║  ██║╚██████╔╝╚██████╔╝   ██║   ███████╗██║  ██║
    ╚══════╝╚═╝  ╚═╝ ╚═════╝  ╚═════╝    ╚═╝   ╚══════╝╚═╝  ╚═╝

                    ⚔️  Console Shooting Game ⚔️
```

### Game Elements
- **Player Ship**: `◄►` (Cyan)
- **Enemy**: `▼` (Red)
- **Bullet**: `|` (Yellow)
- **Walls**: `═ ║` (Blue)


### Compilation

#### Windows (MinGW/GCC)
```bash
g++ -o shooter_game.exe shooter_game.cpp
```

#### Linux/macOS
```bash
g++ -std=c++11 -o shooter_game shooter_game.cpp
```

### Running the Game

#### Windows
```bash
shooter_game.exe
```

#### Linux/macOS
```bash
./shooter_game
```

## 🎯 How to Play

### Objective
Destroy enemies to score points. Reach **100 points** to win the game!

### Scoring System
- Each enemy destroyed: **+10 points**
- Win condition: **100+ points**

### Game Flow
1. Start the game from the main menu
2. Control your ship using arrow keys
3. Fire bullets at enemies using SPACEBAR
4. Avoid letting enemies reach you
5. Reach 100 points to win!

## ⌨️ Controls

### Windows
| Key | Action |
|-----|--------|
| `↑` | Move Up |
| `↓` | Move Down |
| `←` | Move Left |
| `→` | Move Right |
| `SPACE` | Fire Bullet |
| `ESC` | Quit Game |

### Linux/macOS
| Key | Action |
|-----|--------|
| `W` | Move Up |
| `S` | Move Down |
| `A` | Move Left |
| `D` | Move Right |
| `SPACE` | Fire Bullet |
| `ESC` | Quit Game |

## 🎲 Game Mechanics

### Player Mechanics
- **Movement**: 4-directional movement within the game arena
- **Shooting**: Fire unlimited bullets upward
- **Boundary Detection**: Cannot move through walls

### Enemy Mechanics
- **Spawning**: Enemies spawn at random positions
- **Movement**: Vertical oscillation pattern
- **Respawn**: After being destroyed, enemies respawn at new locations
- **AI**: Simple but effective movement algorithm

### Bullet Mechanics
- **Direction**: Bullets move upward from player position
- **Speed**: Fast-moving projectiles
- **Collision**: Bullets disappear upon hitting walls or enemies
- **Limit**: Maximum 100 active bullets

## 🔧 Technical Details

### Object-Oriented Design

The game implements **OOP principles** with clean class separation:

#### Class Hierarchy
```
Player
  ├── Movement system
  ├── Shooting system
  └── Score tracking

Enemy
  ├── AI movement
  ├── Collision detection
  └── Respawn system

Levels
  ├── Maze rendering
  ├── UI display
  └── Game screens

Game
  ├── Game loop
  ├── Input handling
  └── Main controller
```

### Key Features Implementation

#### Cross-Platform Compatibility
```cpp
#ifdef _WIN32
    // Windows-specific code
    #include <windows.h>
    #include <conio.h>
#else
    // Unix-like systems
    #include <unistd.h>
    #include <termios.h>
#endif
```

#### Color System
- Uses ANSI escape codes for colors
- Fallback support for terminals without color

#### Collision Detection
- Character-based collision using `getCharAtxy()`
- Boundary checking for all game objects
- Efficient bullet-enemy collision algorithm

### Performance
- **Frame Rate**: ~20 FPS (50ms sleep)
- **Input Polling**: Real-time with minimal lag
- **Memory**: Efficient with static arrays
- **CPU Usage**: Minimal, suitable for all systems


## 🎨 Code Highlights

### Player Class
```cpp
class Player {
private:
    int playerX, playerY;
    int bulletX[MAX_BULLETS];
    int bulletY[MAX_BULLETS];
    bool isBulletActive[MAX_BULLETS];
public:
    void fireBullet();
    void updateBullets();
    void moveLeft/Right/Up/Down();
    static int score;
};
```

### Enemy Class
```cpp
class Enemy {
private:
    int enemyX, enemyY;
    string direction;
public:
    void move();
    void respawn();
    bool checkCollision(int x, int y);
};
```

### Game Loop
```cpp
while (gameRunning) {
    handleInput();
    updateGameState();
    checkCollisions();
    renderFrame();
    Sleep(50);
}
```

## 🌟 What Makes This Project Stand Out

### Educational Value
- ✅ **OOP Principles**: Demonstrates encapsulation, inheritance, abstraction
- ✅ **Game Development**: Classic game loop pattern
- ✅ **Cross-Platform**: Platform-independent design patterns
- ✅ **Memory Management**: Efficient resource usage
- ✅ **Real-Time Systems**: Handling concurrent events

### Professional Features
- ✅ Clean, modular code structure
- ✅ Comprehensive error handling
- ✅ Well-documented and commented
- ✅ Follows C++ best practices
- ✅ Cross-platform compatibility




## 📚 Learning Resources

This project demonstrates:
- **Game Development Basics**: Game loops, state management
- **OOP in C++**: Classes, inheritance, encapsulation
- **Console Programming**: Terminal manipulation, input handling
- **Cross-Platform Development**: Platform-specific code handling
- **Real-Time Systems**: Event handling, frame timing

