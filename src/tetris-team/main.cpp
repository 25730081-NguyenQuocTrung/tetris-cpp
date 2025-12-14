/*
 * THANH VIEN 5: VONG LAP GAME CHINH & TICH HOP
 * File: main.cpp
 * 
 * Day la file chinh cua chuong trinh
 * Tich hop tat ca cac module tu cac thanh vien khac
 */

#include <iostream>
#include <ctime>
#include <cstdlib>

// Include cac module tu cac thanh vien
#include "structs.h"    // Thanh vien 1
#include "piece.h"      // Thanh vien 2
#include "board.h"      // Thanh vien 3
#include "display.h"    // Thanh vien 4
#include "input.h"      // Thanh vien 5

using namespace std;

// ===================== VONG LAP GAME CHINH =====================

/*
 * Vong lap chinh cua game
 * 
 * Cong viec:
 * 1. Ve man hinh
 * 2. Xu ly input tu ban phim
 * 3. Tu dong lam khoi roi xuong theo thoi gian
 * 4. Kiem tra va xu ly khi khoi cham day
 * 5. Lap lai cho den khi game over
 */
void gameLoop(GameState &game) {
    // Luu thoi diem khoi bat dau roi
    long long lastFallTime = getCurrentTimeMs();
    
    // Vong lap chinh - chay cho den khi game over
    while (!game.gameOver) {
        
        // ========== BUOC 1: VE MAN HINH ==========
        draw(game);
        
        
        // ========== BUOC 2: XU LY INPUT ==========
        if (keyPressed()) {
            char key = getKey();
            
            switch (key) {
                // Di chuyen trai
                case 'a':
                case 'A':
                    moveLeft(game);
                    break;
                    
                // Di chuyen phai
                case 'd':
                case 'D':
                    moveRight(game);
                    break;
                    
                // Xoay khoi
                case 'w':
                case 'W':
                    rotatePiece(game);
                    break;
                    
                // Soft drop (roi nhanh 1 o)
                case 's':
                case 'S':
                    if (moveDown(game)) {
                        game.score += 1;  // Cong 1 diem moi lan soft drop
                    }
                    break;
                    
                // Hard drop (roi thang xuong day)
                case ' ':  // Phim Space
                    hardDrop(game);
                    break;
                    
                // Thoat game
                case 'q':
                case 'Q':
                    game.gameOver = true;
                    break;
                
                // TODO: Xu ly phim mui ten cho Mac/Linux
                // Phim mui ten tren Mac/Linux gui chuoi ESC sequence:
                // ESC [ A = Up
                // ESC [ B = Down
                // ESC [ C = Right
                // ESC [ D = Left
                
                #ifndef _WIN32
                case 27:  // ESC character
                    if (keyPressed()) {
                        getKey();  // Bo qua ky tu '['
                        if (keyPressed()) {
                            char arrow = getKey();
                            switch (arrow) {
                                case 'A':  // Up arrow
                                    rotatePiece(game);
                                    break;
                                case 'B':  // Down arrow
                                    if (moveDown(game)) {
                                        game.score += 1;
                                    }
                                    break;
                                case 'C':  // Right arrow
                                    moveRight(game);
                                    break;
                                case 'D':  // Left arrow
                                    moveLeft(game);
                                    break;
                            }
                        }
                    }
                    break;
                #endif
            }
        }
        
        
        // ========== BUOC 3: TU DONG ROI XUONG ==========
        long long currentTime = getCurrentTimeMs();
        
        // Kiem tra da du thoi gian de roi chua
        if (currentTime - lastFallTime >= game.currentSpeed) {
            
            // Thu di chuyen xuong
            if (!moveDown(game)) {
                // Khong the di chuyen = da cham day hoac khoi khac
                
                // Dat khoi vao bang
                placePiece(game);
                
                // Xoa cac hang day
                int linesRemoved = removeLines(game);
                
                // Cap nhat diem va toc do
                updateScoreAndSpeed(game, linesRemoved);
                
                // Sinh khoi moi
                spawnNewPiece(game);
            }
            
            // Reset thoi gian
            lastFallTime = currentTime;
        }
        
        
        // ========== BUOC 4: DELAY NHO ==========
        // Giam tai CPU, khong can chay qua nhanh
        sleepMs(30);
    }
}


// ===================== HAM MAIN =====================

int main() {
    // Khoi tao bo sinh so ngau nhien
    // QUAN TRONG: Phai goi truoc khi tao khoi
    srand(time(NULL));
    
    // Tao bien trang thai game
    GameState game;
    
    // Khoi tao game
    initGame(game);
    
    // Chay vong lap game chinh
    gameLoop(game);
    
    // Hien thi man hinh ket thuc
    drawGameOver(game);
    
    // Cho nguoi choi nhan phim truoc khi thoat
    getKey();
    
    return 0;
}
