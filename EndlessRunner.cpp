#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

// Constants
const int MAP_WIDTH = 30;
const int MAP_HEIGHT = 25;
const int TRACK_WIDTH = 12;
const int TRACK_START = (MAP_WIDTH - TRACK_WIDTH) / 2;

// Global variables
char gameMap[MAP_HEIGHT][MAP_WIDTH];
int playerX = TRACK_START + TRACK_WIDTH / 2;
int playerY = MAP_HEIGHT - 4;
int lives = 3;
int score = 0;
int distanceCovered = 0;
int speed = 100; // milliseconds delay
int coinCount = 0;
string playerName;
bool gameRunning = true;

// Enemy (Computer player) variables
int enemyX = TRACK_START + TRACK_WIDTH / 2;
int enemyY = 0;
bool enemyActive = false;

// Obstacle and coin structures
struct GameObject {
    int x;
    int y;
    bool active;
    char symbol;
};

GameObject obstacles[10];
GameObject coins[15];

// Function prototypes
void initializeGame();
void drawMap();
void updateGame();
void handleInput();
void moveObstacles();
void moveCoins();
void checkCollisions();
void generateObstacle();
void generateCoin();
void setCursorPosition(int x, int y);
void hideCursor();
void displayUI();
void saveHighScore();
int loadHighScore();
void moveEnemy();
void gameOver();

int main() {
    system("color 0A");
    hideCursor();
    
    cout << "\n\n\t=== ENDLESS RUNNER GAME ===\n\n";
    cout << "\tEnter your name: ";
    getline(cin, playerName);
    
    cout << "\n\tControls:\n";
    cout << "\tA/D - Move Left/Right\n";
    cout << "\tW - Move Forward (limited)\n";
    cout << "\tS - Move Backward (limited)\n";
    cout << "\tESC - Quit\n\n";
    cout << "\tPress any key to start...";
    _getch();
    
    initializeGame();
    
    srand(time(0));
    int frameCounter = 0;
    
    while (gameRunning) {
        if (_kbhit()) {
            handleInput();
        }
        
        frameCounter++;
        if (frameCounter % 5 == 0) {
            updateGame();
            drawMap();
            displayUI();
        }
        
        Sleep(speed);
    }
    
    gameOver();
    return 0;
}

void initializeGame() {
    // Initialize all obstacles and coins as inactive
    for (int i = 0; i < 10; i++) {
        obstacles[i].active = false;
        obstacles[i].symbol = '#';
    }
    
    for (int i = 0; i < 15; i++) {
        coins[i].active = false;
        coins[i].symbol = '$';
    }
}

void drawMap() {
    system("cls");
    
    // Clear map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            gameMap[i][j] = ' ';
        }
    }
    
    // Draw track boundaries
    for (int i = 0; i < MAP_HEIGHT; i++) {
        gameMap[i][TRACK_START] = '|';
        gameMap[i][TRACK_START + TRACK_WIDTH - 1] = '|';
    }
    
    // Draw obstacles
    for (int i = 0; i < 10; i++) {
        if (obstacles[i].active) {
            if (obstacles[i].y >= 0 && obstacles[i].y < MAP_HEIGHT &&
                obstacles[i].x >= 0 && obstacles[i].x < MAP_WIDTH) {
                gameMap[obstacles[i].y][obstacles[i].x] = '#';
                gameMap[obstacles[i].y][obstacles[i].x + 1] = '#';
            }
        }
    }
    
    // Draw coins
    for (int i = 0; i < 15; i++) {
        if (coins[i].active) {
            if (coins[i].y >= 0 && coins[i].y < MAP_HEIGHT &&
                coins[i].x >= 0 && coins[i].x < MAP_WIDTH) {
                gameMap[coins[i].y][coins[i].x] = '$';
            }
        }
    }
    
    // Draw enemy (computer player)
    if (enemyActive && enemyY >= 0 && enemyY < MAP_HEIGHT - 2) {
        gameMap[enemyY][enemyX] = 'V';
        gameMap[enemyY + 1][enemyX - 1] = '<';
        gameMap[enemyY + 1][enemyX + 1] = '>';
    }
    
    // Draw player
    if (playerY >= 0 && playerY < MAP_HEIGHT - 2) {
        gameMap[playerY][playerX] = '^';
        gameMap[playerY + 1][playerX - 1] = '/';
        gameMap[playerY + 1][playerX] = '|';
        gameMap[playerY + 1][playerX + 1] = '\\';
        gameMap[playerY + 2][playerX] = '|';
    }
    
    // Display map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        cout << "\t";
        for (int j = 0; j < MAP_WIDTH; j++) {
            cout << gameMap[i][j];
        }
        cout << endl;
    }
}

void updateGame() {
    distanceCovered += 10;
    score += 1;
    
    // Increase speed at milestones
    if (distanceCovered == 1000 && speed > 50) {
        speed = 75;
    } else if (distanceCovered == 2000 && speed > 30) {
        speed = 50;
        enemyActive = true; // Activate enemy at 2000m
        enemyY = 0;
    } else if (distanceCovered > 2000 && distanceCovered % 1000 == 0 && speed > 20) {
        speed -= 5;
    }
    
    moveObstacles();
    moveCoins();
    
    if (enemyActive) {
        moveEnemy();
    }
    
    // Generate new obstacles randomly
    if (rand() % 10 < 3) {
        generateObstacle();
    }
    
    // Generate new coins randomly
    if (rand() % 8 < 3) {
        generateCoin();
    }
    
    checkCollisions();
}

void moveObstacles() {
    for (int i = 0; i < 10; i++) {
        if (obstacles[i].active) {
            obstacles[i].y++;
            
            // Deactivate if off screen
            if (obstacles[i].y >= MAP_HEIGHT) {
                obstacles[i].active = false;
            }
        }
    }
}

void moveCoins() {
    for (int i = 0; i < 15; i++) {
        if (coins[i].active) {
            coins[i].y++;
            
            // Deactivate if off screen
            if (coins[i].y >= MAP_HEIGHT) {
                coins[i].active = false;
            }
        }
    }
}

void moveEnemy() {
    // Simple AI: enemy follows player
    if (enemyY < playerY - 5) {
        enemyY++;
    }
    
    if (enemyX < playerX && enemyX < TRACK_START + TRACK_WIDTH - 3) {
        if (rand() % 3 == 0) enemyX++;
    } else if (enemyX > playerX && enemyX > TRACK_START + 2) {
        if (rand() % 3 == 0) enemyX--;
    }
    
    // Check collision with player
    if (abs(enemyX - playerX) <= 1 && abs(enemyY - playerY) <= 2) {
        lives--;
        enemyY = 0;
        enemyX = TRACK_START + TRACK_WIDTH / 2;
    }
}

void checkCollisions() {
    // Check obstacle collisions
    for (int i = 0; i < 10; i++) {
        if (obstacles[i].active) {
            if (abs(obstacles[i].x - playerX) <= 1 && 
                abs(obstacles[i].y - playerY) <= 2) {
                lives--;
                obstacles[i].active = false;
                
                if (lives <= 0) {
                    gameRunning = false;
                }
            }
        }
    }
    
    // Check coin collisions
    for (int i = 0; i < 15; i++) {
        if (coins[i].active) {
            if (abs(coins[i].x - playerX) <= 1 && 
                abs(coins[i].y - playerY) <= 2) {
                score += 50;
                coinCount++;
                coins[i].active = false;
            }
        }
    }
}

void generateObstacle() {
    for (int i = 0; i < 10; i++) {
        if (!obstacles[i].active) {
            obstacles[i].x = TRACK_START + 2 + (rand() % (TRACK_WIDTH - 5));
            obstacles[i].y = 0;
            obstacles[i].active = true;
            break;
        }
    }
}

void generateCoin() {
    for (int i = 0; i < 15; i++) {
        if (!coins[i].active) {
            coins[i].x = TRACK_START + 2 + (rand() % (TRACK_WIDTH - 4));
            coins[i].y = 0;
            coins[i].active = true;
            break;
        }
    }
}

void handleInput() {
    char key = _getch();
    
    if (key == 27) { // ESC key
        gameRunning = false;
    } else if (key == 'a' || key == 'A') {
        // Move left
        if (playerX > TRACK_START + 2) {
            playerX--;
        }
    } else if (key == 'd' || key == 'D') {
        // Move right
        if (playerX < TRACK_START + TRACK_WIDTH - 3) {
            playerX++;
        }
    } else if (key == 'w' || key == 'W') {
        // Move forward (limited)
        if (playerY > MAP_HEIGHT / 2) {
            playerY--;
        }
    } else if (key == 's' || key == 'S') {
        // Move backward (limited)
        if (playerY < MAP_HEIGHT - 4) {
            playerY++;
        }
    }
}

void displayUI() {
    cout << "\n\t========================================\n";
    cout << "\tPlayer: " << playerName << "\t\tLives: " << lives << "\n";
    cout << "\tDistance: " << distanceCovered << "m\t\tScore: " << score << "\n";
    cout << "\tCoins: " << coinCount << "\t\t";
    if (enemyActive) {
        cout << "ENEMY ACTIVE!";
    }
    cout << "\n\t========================================\n";
}

void setCursorPosition(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void saveHighScore() {
    int highScore = loadHighScore();
    
    if (score > highScore) {
        ofstream file("highscore.txt");
        if (file.is_open()) {
            file << playerName << endl;
            file << score << endl;
            file.close();
        }
    }
}

int loadHighScore() {
    ifstream file("highscore.txt");
    string name;
    int highScore = 0;
    
    if (file.is_open()) {
        getline(file, name);
        file >> highScore;
        file.close();
    }
    
    return highScore;
}

void gameOver() {
    system("cls");
    
    cout << "\n\n\t========================================\n";
    cout << "\t         GAME OVER!                     \n";
    cout << "\t========================================\n\n";
    cout << "\tPlayer: " << playerName << "\n";
    cout << "\tFinal Score: " << score << "\n";
    cout << "\tDistance Covered: " << distanceCovered << "m\n";
    cout << "\tCoins Collected: " << coinCount << "\n\n";
    
    int highScore = loadHighScore();
    saveHighScore();
    
    cout << "\tHigh Score: " << (score > highScore ? score : highScore) << "\n\n";
    
    if (score > highScore) {
        cout << "\t*** NEW HIGH SCORE! ***\n\n";
    }
    
    cout << "\t========================================\n";
    cout << "\tPress any key to exit...";
    _getch();
}
