#include <iostream>
#include <cstdio>
#include <ctime>
#include <vector>
#include <string>
#include <cstring>

// Platform-specific includes
#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
    #define CLEAR_SCREEN "cls"
#else
    #include <unistd.h>
    #include <termios.h>
    #include <sys/ioctl.h>
    #define CLEAR_SCREEN "clear"
    #define Sleep(x) usleep((x)*1000)
#endif

using namespace std;

// ANSI Color codes for cross-platform support
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"

// Game constants
const int MAX_BULLETS = 100;
const int MAZE_WIDTH = 41;
const int MAZE_HEIGHT = 18;
const int WIN_SCORE = 100;

// Cross-platform console utilities
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD CursorPosition;

    void gotoxy(int x, int y) {
        CursorPosition.X = x;
        CursorPosition.Y = y;
        SetConsoleCursorPosition(console, CursorPosition);
    }

    char getCharAtxy(short int x, short int y) {
        CHAR_INFO ci;
        COORD xy = {0, 0};
        SMALL_RECT rect = {x, y, x, y};
        COORD coordBufSize = {1, 1};
        return ReadConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), &ci, coordBufSize, xy, &rect) 
               ? ci.Char.AsciiChar : ' ';
    }

    // Windows already has kbhit() and getch() in conio.h
    // No need to redefine them
#else
    void gotoxy(int x, int y) {
        printf("\033[%d;%dH", y + 1, x + 1);
    }

    char getCharAtxy(short int x, short int y) {
        return ' '; // Simplified for cross-platform
    }

    bool kbhit() {
        termios term;
        tcgetattr(0, &term);
        termios term2 = term;
        term2.c_lflag &= ~ICANON;
        tcsetattr(0, TCSANOW, &term2);
        int byteswaiting;
        ioctl(0, FIONREAD, &byteswaiting);
        tcsetattr(0, TCSANOW, &term);
        return byteswaiting > 0;
    }

    int getch() {
        char buf = 0;
        termios old = {0};
        fflush(stdout);
        if(tcgetattr(0, &old) < 0) perror("tcsetattr()");
        old.c_lflag &= ~ICANON;
        old.c_lflag &= ~ECHO;
        old.c_cc[VMIN] = 1;
        old.c_cc[VTIME] = 0;
        if(tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
        if(read(0, &buf, 1) < 0) perror("read()");
        old.c_lflag |= ICANON;
        old.c_lflag |= ECHO;
        if(tcsetattr(0, TCSADRAIN, &old) < 0) perror("tcsetattr ~ICANON");
        return buf;
    }
#endif

// Forward declarations
class Player;
class Enemy;
class Levels;

// ==================== PLAYER CLASS ====================
class Player {
private:
    int playerX;
    int playerY;
    int bulletX[MAX_BULLETS];
    int bulletY[MAX_BULLETS];
    int bulletCount;
    bool isBulletActive[MAX_BULLETS];

public:
    static int score;
    
    Player() {
        playerX = 2;
        playerY = 2;
        bulletCount = 0;
        for(int i = 0; i < MAX_BULLETS; i++) {
            isBulletActive[i] = false;
        }
    }

    ~Player() {}

    // Getters
    int getX() const { return playerX; }
    int getY() const { return playerY; }
    int getBulletCount() const { return bulletCount; }
    int getBulletX(int index) const { return bulletX[index]; }
    int getBulletY(int index) const { return bulletY[index]; }
    bool getIsBulletActive(int index) const { return isBulletActive[index]; }

    // Display player
    void printPlayer() const {
        gotoxy(playerX, playerY);
        cout << CYAN << "◄►" << RESET;
    }

    void erasePlayer() {
        gotoxy(playerX, playerY);
        cout << "  ";
    }

    // Movement functions
    void moveLeft() {
        char next = getCharAtxy(playerX - 1, playerY);
        if (next == ' ' && playerX > 1) {
            erasePlayer();
            playerX--;
            printPlayer();
        }
    }

    void moveRight() {
        char next = getCharAtxy(playerX + 3, playerY);
        if (next == ' ' && playerX < MAZE_WIDTH - 3) {
            erasePlayer();
            playerX++;
            printPlayer();
        }
    }

    void moveUp() {
        char next = getCharAtxy(playerX, playerY - 1);
        if (next == ' ' && playerY > 1) {
            erasePlayer();
            playerY--;
            printPlayer();
        }
    }

    void moveDown() {
        char next = getCharAtxy(playerX, playerY + 1);
        if (next == ' ' && playerY < MAZE_HEIGHT - 2) {
            erasePlayer();
            playerY++;
            printPlayer();
        }
    }

    // Bullet functions
    void fireBullet() {
        if (bulletCount < MAX_BULLETS) {
            bulletX[bulletCount] = playerX + 2;
            bulletY[bulletCount] = playerY;
            isBulletActive[bulletCount] = true;
            bulletCount++;
        }
    }

    void updateBullets() {
        for (int i = 0; i < bulletCount; i++) {
            if (isBulletActive[i]) {
                // Erase old position
                gotoxy(bulletX[i], bulletY[i]);
                cout << " ";
                
                // Move bullet up
                bulletY[i]--;
                
                // Check boundaries
                if (bulletY[i] <= 0 || getCharAtxy(bulletX[i], bulletY[i]) == '*') {
                    isBulletActive[i] = false;
                } else {
                    // Draw bullet
                    gotoxy(bulletX[i], bulletY[i]);
                    cout << YELLOW << "|" << RESET;
                }
            }
        }
    }

    void deactivateBullet(int index) {
        if (index >= 0 && index < bulletCount) {
            isBulletActive[index] = false;
            gotoxy(bulletX[index], bulletY[index]);
            cout << " ";
        }
    }

    void printScore() const {
        gotoxy(50, 2);
        cout << GREEN << "Score: " << score << RESET;
    }
};

int Player::score = 0;

// ==================== ENEMY CLASS ====================
class Enemy {
private:
    int enemyX;
    int enemyY;
    string direction;

public:
    Enemy() {
        enemyX = 30;
        enemyY = 10;
        direction = "Down";
    }

    int getX() const { return enemyX; }
    int getY() const { return enemyY; }

    void printEnemy() const {
        gotoxy(enemyX, enemyY);
        cout << RED << "▼" << RESET;
    }

    void eraseEnemy() {
        gotoxy(enemyX, enemyY);
        cout << " ";
    }

    void move() {
        eraseEnemy();
        
        if (direction == "Down") {
            if (enemyY < MAZE_HEIGHT - 3 && getCharAtxy(enemyX, enemyY + 1) == ' ') {
                enemyY++;
            } else {
                direction = "Up";
            }
        } else {
            if (enemyY > 2 && getCharAtxy(enemyX, enemyY - 1) == ' ') {
                enemyY--;
            } else {
                direction = "Down";
            }
        }
        
        printEnemy();
    }

    void respawn() {
        eraseEnemy();
        enemyX = 20 + (rand() % 15);
        enemyY = 5 + (rand() % 8);
        direction = (rand() % 2 == 0) ? "Down" : "Up";
        printEnemy();
    }

    bool checkCollision(int x, int y) {
        return (x == enemyX && y == enemyY);
    }
};

// ==================== LEVELS CLASS ====================
class Levels {
public:
    void drawMaze() {
        cout << BLUE;
        for (int i = 0; i < MAZE_HEIGHT; i++) {
            for (int j = 0; j < MAZE_WIDTH; j++) {
                if (i == 0 || i == MAZE_HEIGHT - 1) {
                    cout << "═";
                } else if (j == 0 || j == MAZE_WIDTH - 1) {
                    cout << "║";
                } else {
                    cout << " ";
                }
            }
            cout << endl;
        }
        cout << RESET;
    }

    void drawTitle() {
        system(CLEAR_SCREEN);
        cout << CYAN << BOLD;
        cout << "\n\n";
        cout << "    ███████╗██╗  ██╗ ██████╗  ██████╗ ████████╗███████╗██████╗ \n";
        cout << "    ██╔════╝██║  ██║██╔═══██╗██╔═══██╗╚══██╔══╝██╔════╝██╔══██╗\n";
        cout << "    ███████╗███████║██║   ██║██║   ██║   ██║   █████╗  ██████╔╝\n";
        cout << "    ╚════██║██╔══██║██║   ██║██║   ██║   ██║   ██╔══╝  ██╔══██╗\n";
        cout << "    ███████║██║  ██║╚██████╔╝╚██████╔╝   ██║   ███████╗██║  ██║\n";
        cout << "    ╚══════╝╚═╝  ╚═╝ ╚═════╝  ╚═════╝    ╚═╝   ╚══════╝╚═╝  ╚═╝\n";
        cout << RESET;
        cout << "\n";
        cout << GREEN << "                    ⚔️  Console Shooting Game ⚔️\n" << RESET;
        cout << "\n";
    }

    void showInstructions() {
        gotoxy(50, 5);
        cout << YELLOW << "Controls:" << RESET;
        gotoxy(50, 6);
        cout << "↑ - Move Up";
        gotoxy(50, 7);
        cout << "↓ - Move Down";
        gotoxy(50, 8);
        cout << "← - Move Left";
        gotoxy(50, 9);
        cout << "→ - Move Right";
        gotoxy(50, 10);
        cout << "Space - Fire";
        gotoxy(50, 11);
        cout << "ESC - Quit";
        gotoxy(50, 13);
        cout << MAGENTA << "Goal: Score " << WIN_SCORE << " points!" << RESET;
    }

    void showGameOver(int finalScore) {
        system(CLEAR_SCREEN);
        cout << RED << BOLD;
        cout << "\n\n";
        cout << "    ╔═══════════════════════════════════════════╗\n";
        cout << "    ║                                           ║\n";
        cout << "    ║            GAME OVER!                     ║\n";
        cout << "    ║                                           ║\n";
        cout << "    ║       Final Score: " << finalScore << "                  ║\n";
        cout << "    ║                                           ║\n";
        cout << "    ╚═══════════════════════════════════════════╝\n";
        cout << RESET;
    }

    void showWinScreen(int finalScore) {
        system(CLEAR_SCREEN);
        cout << GREEN << BOLD;
        cout << "\n\n";
        cout << "    ╔═══════════════════════════════════════════╗\n";
        cout << "    ║                                           ║\n";
        cout << "    ║         🎉 YOU WIN! 🎉                   ║\n";
        cout << "    ║                                           ║\n";
        cout << "    ║       Final Score: " << finalScore << "                 ║\n";
        cout << "    ║                                           ║\n";
        cout << "    ╚═══════════════════════════════════════════╝\n";
        cout << RESET;
    }
};

// ==================== GAME CLASS ====================
class Game {
private:
    Player player;
    Enemy enemy;
    Levels level;
    int timer;
    bool gameRunning;

public:
    Game() : timer(0), gameRunning(true) {
        srand(time(0));
    }

    void showMenu() {
        level.drawTitle();
        cout << "\n";
        cout << CYAN << "    ╔════════════════════════════════╗\n";
        cout << "    ║         MAIN MENU              ║\n";
        cout << "    ╚════════════════════════════════╝\n" << RESET;
        cout << "\n";
        cout << GREEN << "    1. " << RESET << "Start Game\n";
        cout << GREEN << "    2. " << RESET << "Instructions\n";
        cout << GREEN << "    3. " << RESET << "Exit\n";
        cout << "\n";
        cout << YELLOW << "    Enter your choice: " << RESET;
    }

    void showGameInstructions() {
        system(CLEAR_SCREEN);
        cout << CYAN << BOLD << "\n    GAME INSTRUCTIONS\n" << RESET;
        cout << "    ═══════════════════\n\n";
        cout << "    • Use arrow keys to move your ship" << CYAN << " (◄►)" << RESET << "\n";
        cout << "    • Press SPACEBAR to fire bullets\n";
        cout << "    • Destroy enemies" << RED << " (▼)" << RESET << " to score points\n";
        cout << "    • Each hit = 10 points\n";
        cout << "    • Reach " << WIN_SCORE << " points to win!\n";
        cout << "    • Press ESC to quit anytime\n\n";
        cout << YELLOW << "    Press any key to return to menu..." << RESET;
        getch();
    }

    void gameLoop() {
        system(CLEAR_SCREEN);
        level.drawMaze();
        player.printPlayer();
        enemy.printEnemy();
        level.showInstructions();

        while (gameRunning) {
            Sleep(50);
            
            // Handle input
            #ifdef _WIN32
                // Windows: Use GetAsyncKeyState for responsive controls
                if (GetAsyncKeyState(VK_LEFT) & 0x8000) player.moveLeft();
                if (GetAsyncKeyState(VK_RIGHT) & 0x8000) player.moveRight();
                if (GetAsyncKeyState(VK_UP) & 0x8000) player.moveUp();
                if (GetAsyncKeyState(VK_DOWN) & 0x8000) player.moveDown();
                if (GetAsyncKeyState(VK_SPACE) & 0x8000) player.fireBullet();
                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) gameRunning = false;
            #else
                // Linux/Mac: Use kbhit and getch
                if (kbhit()) {
                    int ch = getch();
                    if (ch == 27) { // ESC
                        gameRunning = false;
                    } else if (ch == 'a' || ch == 'A') {
                        player.moveLeft();
                    } else if (ch == 'd' || ch == 'D') {
                        player.moveRight();
                    } else if (ch == 'w' || ch == 'W') {
                        player.moveUp();
                    } else if (ch == 's' || ch == 'S') {
                        player.moveDown();
                    } else if (ch == ' ') {
                        player.fireBullet();
                    }
                }
            #endif

            // Update game state
            player.updateBullets();
            
            if (timer % 3 == 0) {
                enemy.move();
            }

            // Check collisions
            checkBulletEnemyCollision();

            // Display score
            player.printScore();

            // Check win condition
            if (Player::score >= WIN_SCORE) {
                level.showWinScreen(Player::score);
                Sleep(3000);
                gameRunning = false;
            }

            timer++;
        }
    }

    void checkBulletEnemyCollision() {
        for (int i = 0; i < player.getBulletCount(); i++) {
            if (player.getIsBulletActive(i)) {
                if (enemy.checkCollision(player.getBulletX(i), player.getBulletY(i))) {
                    Player::score += 10;
                    player.deactivateBullet(i);
                    enemy.respawn();
                }
            }
        }
    }

    void run() {
        int choice;
        do {
            showMenu();
            cin >> choice;

            switch (choice) {
                case 1:
                    Player::score = 0;
                    gameRunning = true;
                    gameLoop();
                    break;
                case 2:
                    showGameInstructions();
                    break;
                case 3:
                    cout << GREEN << "\n    Thanks for playing! Goodbye!\n\n" << RESET;
                    break;
                default:
                    cout << RED << "\n    Invalid choice! Please try again.\n" << RESET;
                    Sleep(1500);
            }
        } while (choice != 3);
    }
};

// ==================== MAIN ====================
int main() {
    Game game;
    game.run();
    return 0;
}