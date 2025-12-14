/*
 * TETRIS CONSOLE GAME
 * Game xep hinh Tetris chay tren console
 * Viet bang C++ su dung struct
 * Danh cho sinh vien dai hoc nam 2
 */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/time.h>
#endif

using namespace std;

// ===================== HANG SO GAME =====================
const int BOARD_WIDTH = 10;    // Chieu rong bang (10 cot)
const int BOARD_HEIGHT = 20;   // Chieu cao bang (20 hang)
const int PIECE_SIZE = 4;      // Kich thuoc toi da cua 1 khoi (4x4)

// ===================== CAC STRUCT =====================

// Struct dai dien cho 1 khoi Tetris (Tetromino)
struct Piece {
    int shape[PIECE_SIZE][PIECE_SIZE];  // Hinh dang khoi (ma tran 4x4)
    int x, y;                            // Vi tri cua khoi tren bang
    int type;                            // Loai khoi (0-6)
    char symbol;                         // Ky tu hien thi
};

// Struct chua trang thai game
struct GameState {
    int board[BOARD_HEIGHT][BOARD_WIDTH];  // Bang choi (0 = trong, 1+ = co khoi)
    Piece currentPiece;                     // Khoi dang roi
    Piece nextPiece;                        // Khoi tiep theo
    int score;                              // Diem so
    int level;                              // Cap do
    int linesCleared;                       // So hang da xoa
    int baseSpeed;                          // Toc do co ban (ms)
    int currentSpeed;                       // Toc do hien tai (ms)
    bool gameOver;                          // Trang thai ket thuc game
};

// ===================== HINH DANG 7 KHOI TETRIS =====================
// Moi khoi la ma tran 4x4, 1 = co o vuong, 0 = trong
const int SHAPES[7][PIECE_SIZE][PIECE_SIZE] = {
    // I - Thanh dai
    {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    // O - Hinh vuong
    {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    },
    // T - Hinh chu T
    {
        {0, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 1, 0, 0},
        {0, 0, 0, 0}
    },
    // S - Hinh chu S
    {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0}
    },
    // Z - Hinh chu Z
    {
        {0, 0, 0, 0},
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    },
    // J - Hinh chu J
    {
        {0, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 0}
    },
    // L - Hinh chu L
    {
        {0, 0, 0, 0},
        {1, 1, 1, 0},
        {1, 0, 0, 0},
        {0, 0, 0, 0}
    }
};

// Ky tu hien thi cho moi loai khoi
const char PIECE_SYMBOLS[7] = {'I', 'O', 'T', 'S', 'Z', 'J', 'L'};

// ===================== HAM HO TRO HE THONG =====================

// Xoa man hinh console
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Kiem tra xem co phim duoc nhan khong (non-blocking)
#ifdef _WIN32
bool keyPressed() {
    return _kbhit();
}

char getKey() {
    return _getch();
}

void sleepMs(int ms) {
    Sleep(ms);
}
#else
// Phien ban Linux/Mac
bool keyPressed() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if (ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
}

char getKey() {
    struct termios oldt, newt;
    char ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void sleepMs(int ms) {
    usleep(ms * 1000);
}
#endif

// Lay thoi gian hien tai (milliseconds)
long long getCurrentTimeMs() {
    #ifdef _WIN32
        return GetTickCount();
    #else
        struct timeval tv;
        gettimeofday(&tv, NULL);
        return tv.tv_sec * 1000LL + tv.tv_usec / 1000;
    #endif
}

// ===================== HAM KHOI TAO =====================

// Tao mot khoi moi ngau nhien
Piece createPiece() {
    Piece p;
    p.type = rand() % 7;  // Chon ngau nhien 1 trong 7 loai
    p.symbol = PIECE_SYMBOLS[p.type];
    p.x = BOARD_WIDTH / 2 - 2;  // Bat dau o giua bang
    p.y = 0;                     // Bat dau tu dinh
    
    // Sao chep hinh dang vao khoi
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            p.shape[i][j] = SHAPES[p.type][i][j];
        }
    }
    return p;
}

// Khoi tao trang thai game ban dau
void initGame(GameState &game) {
    // Xoa bang choi
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            game.board[i][j] = 0;
        }
    }
    
    // Khoi tao cac gia tri ban dau
    game.score = 0;
    game.level = 1;
    game.linesCleared = 0;
    game.baseSpeed = 500;      // 500ms cho moi lan roi
    game.currentSpeed = game.baseSpeed;
    game.gameOver = false;
    
    // Tao khoi dau tien va khoi tiep theo
    srand(time(NULL));
    game.currentPiece = createPiece();
    game.nextPiece = createPiece();
}

// ===================== HAM KIEM TRA VA CHAM =====================

// Kiem tra xem khoi co the dat o vi tri (newX, newY) khong
bool canPlace(GameState &game, Piece &piece, int newX, int newY) {
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            if (piece.shape[i][j] == 1) {
                int boardX = newX + j;
                int boardY = newY + i;
                
                // Kiem tra ra ngoai bien
                if (boardX < 0 || boardX >= BOARD_WIDTH) return false;
                if (boardY < 0 || boardY >= BOARD_HEIGHT) return false;
                
                // Kiem tra va cham voi khoi da dat
                if (game.board[boardY][boardX] != 0) return false;
            }
        }
    }
    return true;
}

// ===================== HAM XOAY KHOI =====================

// Xoay khoi 90 do theo chieu kim dong ho
void rotatePiece(GameState &game) {
    Piece rotated = game.currentPiece;
    
    // Xoay ma tran 90 do
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            rotated.shape[i][j] = game.currentPiece.shape[PIECE_SIZE - 1 - j][i];
        }
    }
    
    // Chi xoay neu khong bi va cham
    if (canPlace(game, rotated, rotated.x, rotated.y)) {
        game.currentPiece = rotated;
    }
}

// ===================== HAM DI CHUYEN KHOI =====================

// Di chuyen khoi sang trai
void moveLeft(GameState &game) {
    if (canPlace(game, game.currentPiece, game.currentPiece.x - 1, game.currentPiece.y)) {
        game.currentPiece.x--;
    }
}

// Di chuyen khoi sang phai
void moveRight(GameState &game) {
    if (canPlace(game, game.currentPiece, game.currentPiece.x + 1, game.currentPiece.y)) {
        game.currentPiece.x++;
    }
}

// Di chuyen khoi xuong duoi
bool moveDown(GameState &game) {
    if (canPlace(game, game.currentPiece, game.currentPiece.x, game.currentPiece.y + 1)) {
        game.currentPiece.y++;
        return true;  // Di chuyen thanh cong
    }
    return false;  // Khong the di chuyen (cham day hoac khoi khac)
}

// Tha khoi roi thang xuong day
void hardDrop(GameState &game) {
    while (moveDown(game)) {
        game.score += 2;  // Cong them diem khi hard drop
    }
}

// ===================== HAM DAT KHOI VA XOA HANG =====================

// Dat khoi hien tai vao bang
void placePiece(GameState &game) {
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            if (game.currentPiece.shape[i][j] == 1) {
                int boardX = game.currentPiece.x + j;
                int boardY = game.currentPiece.y + i;
                if (boardY >= 0 && boardY < BOARD_HEIGHT &&
                    boardX >= 0 && boardX < BOARD_WIDTH) {
                    game.board[boardY][boardX] = game.currentPiece.type + 1;
                }
            }
        }
    }
}

// Xoa cac hang da day va tra ve so hang da xoa
int removeLines(GameState &game) {
    int linesRemoved = 0;
    
    // Duyet tu duoi len
    for (int i = BOARD_HEIGHT - 1; i >= 0; i--) {
        bool fullLine = true;
        
        // Kiem tra hang co day khong
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (game.board[i][j] == 0) {
                fullLine = false;
                break;
            }
        }
        
        if (fullLine) {
            linesRemoved++;
            
            // Di chuyen tat ca cac hang phia tren xuong
            for (int k = i; k > 0; k--) {
                for (int j = 0; j < BOARD_WIDTH; j++) {
                    game.board[k][j] = game.board[k - 1][j];
                }
            }
            
            // Xoa hang tren cung
            for (int j = 0; j < BOARD_WIDTH; j++) {
                game.board[0][j] = 0;
            }
            
            // Kiem tra lai hang hien tai (vi cac hang da di chuyen xuong)
            i++;
        }
    }
    
    return linesRemoved;
}

// Cap nhat diem va toc do sau khi xoa hang
void updateScoreAndSpeed(GameState &game, int linesRemoved) {
    if (linesRemoved == 0) return;
    
    // Tinh diem (nhieu hang hon = diem cao hon)
    int points[] = {0, 100, 300, 500, 800};  // 1, 2, 3, 4 hang
    game.score += points[linesRemoved] * game.level;
    
    // Cap nhat tong so hang da xoa
    game.linesCleared += linesRemoved;
    
    // Tang level moi 10 hang
    game.level = 1 + game.linesCleared / 10;
    
    // Tang toc do (giam thoi gian delay)
    // Toc do = baseSpeed - (level * 40), toi thieu la 100ms
    game.currentSpeed = game.baseSpeed - (game.level - 1) * 40;
    if (game.currentSpeed < 100) {
        game.currentSpeed = 100;
    }
}

// Sinh khoi moi
void spawnNewPiece(GameState &game) {
    game.currentPiece = game.nextPiece;
    game.nextPiece = createPiece();
    
    // Kiem tra game over
    if (!canPlace(game, game.currentPiece, game.currentPiece.x, game.currentPiece.y)) {
        game.gameOver = true;
    }
}

// ===================== HAM VE GIAO DIEN =====================

// Ve toan bo man hinh game
void draw(GameState &game) {
    clearScreen();
    
    // Tao mang tam de ve (gom ca khoi dang roi)
    char display[BOARD_HEIGHT][BOARD_WIDTH];
    
    // Sao chep bang vao display
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (game.board[i][j] == 0) {
                display[i][j] = ' ';
            } else {
                display[i][j] = '#';  // Khoi da dat
            }
        }
    }
    
    // Ve khoi dang roi
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            if (game.currentPiece.shape[i][j] == 1) {
                int boardX = game.currentPiece.x + j;
                int boardY = game.currentPiece.y + i;
                if (boardY >= 0 && boardY < BOARD_HEIGHT &&
                    boardX >= 0 && boardX < BOARD_WIDTH) {
                    display[boardY][boardX] = game.currentPiece.symbol;
                }
            }
        }
    }
    
    // In tieu de
    cout << "\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║         TETRIS CONSOLE GAME          ║\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
    
    // Ve bang choi va thong tin
    cout << "  +";
    for (int j = 0; j < BOARD_WIDTH * 2; j++) cout << "-";
    cout << "+     NEXT PIECE:\n";
    
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        cout << "  |";
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (display[i][j] == ' ') {
                cout << "  ";  // O trong
            } else {
                cout << display[i][j] << " ";  // Khoi
            }
        }
        cout << "|";
        
        // Ve thong tin ben phai
        if (i == 1) {
            cout << "     +--------+";
        } else if (i >= 2 && i <= 5) {
            cout << "     |";
            int row = i - 2;
            for (int j = 0; j < PIECE_SIZE; j++) {
                if (game.nextPiece.shape[row][j] == 1) {
                    cout << game.nextPiece.symbol << " ";
                } else {
                    cout << "  ";
                }
            }
            cout << "|";
        } else if (i == 6) {
            cout << "     +--------+";
        } else if (i == 8) {
            cout << "     SCORE: " << game.score;
        } else if (i == 10) {
            cout << "     LEVEL: " << game.level;
        } else if (i == 12) {
            cout << "     LINES: " << game.linesCleared;
        } else if (i == 14) {
            cout << "     SPEED: " << game.currentSpeed << "ms";
        } else if (i == 17) {
            cout << "     CONTROLS:";
        } else if (i == 18) {
            cout << "     A/D - Move";
        } else if (i == 19) {
            cout << "     W   - Rotate";
        }
        cout << "\n";
    }
    
    // Ve day bang
    cout << "  +";
    for (int j = 0; j < BOARD_WIDTH * 2; j++) cout << "-";
    cout << "+     S   - Soft Drop\n";
    cout << "                               SPACE - Hard Drop\n";
    cout << "                               Q     - Quit\n";
}

// Ve man hinh game over
void drawGameOver(GameState &game) {
    clearScreen();
    cout << "\n\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║            GAME OVER!                ║\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
    cout << "       Final Score: " << game.score << "\n";
    cout << "       Level: " << game.level << "\n";
    cout << "       Lines Cleared: " << game.linesCleared << "\n\n";
    cout << "       Press any key to exit...\n";
}

// ===================== VONG LAP GAME CHINH =====================

void gameLoop(GameState &game) {
    long long lastFallTime = getCurrentTimeMs();
    
    while (!game.gameOver) {
        // Ve man hinh
        draw(game);
        
        // Xu ly input
        if (keyPressed()) {
            char key = getKey();
            
            switch (key) {
                case 'a':
                case 'A':
                    moveLeft(game);
                    break;
                case 'd':
                case 'D':
                    moveRight(game);
                    break;
                case 'w':
                case 'W':
                    rotatePiece(game);
                    break;
                case 's':
                case 'S':
                    if (moveDown(game)) {
                        game.score += 1;  // Cong diem khi soft drop
                    }
                    break;
                case ' ':  // Space - hard drop
                    hardDrop(game);
                    break;
                case 'q':
                case 'Q':
                    game.gameOver = true;
                    break;
                    
                // Xu ly phim mui ten (Linux/Mac)
                #ifndef _WIN32
                case 27:  // ESC sequence cho phim mui ten
                    if (keyPressed()) {
                        getKey();  // Bo qua '['
                        if (keyPressed()) {
                            char arrow = getKey();
                            switch (arrow) {
                                case 'A': rotatePiece(game); break;      // Up
                                case 'B':                                 // Down
                                    if (moveDown(game)) game.score += 1;
                                    break;
                                case 'C': moveRight(game); break;         // Right
                                case 'D': moveLeft(game); break;          // Left
                            }
                        }
                    }
                    break;
                #endif
            }
        }
        
        // Tu dong roi xuong theo toc do hien tai
        long long currentTime = getCurrentTimeMs();
        if (currentTime - lastFallTime >= game.currentSpeed) {
            if (!moveDown(game)) {
                // Khoi da cham day hoac khoi khac
                placePiece(game);
                
                // Xoa hang va cap nhat diem
                int lines = removeLines(game);
                updateScoreAndSpeed(game, lines);
                
                // Sinh khoi moi
                spawnNewPiece(game);
            }
            lastFallTime = currentTime;
        }
        
        // Delay nho de giam tai CPU
        sleepMs(30);
    }
}

// ===================== HAM MAIN =====================

int main() {
    // Khoi tao game
    GameState game;
    initGame(game);
    
    // Chay vong lap game
    gameLoop(game);
    
    // Hien thi man hinh ket thuc
    drawGameOver(game);
    
    // Cho nguoi choi nhan phim
    getKey();
    
    return 0;
}