/*
 * THANH VIEN 4: HIEN THI GIAO DIEN
 * File: display.cpp
 */

#include "display.h"
#include <iostream>
#include <cstdlib>

using namespace std;

// ===================== IMPLEMENT CAC HAM =====================

void clearScreen() {
    // TODO: Hoan thanh ham nay
    
    #ifdef _WIN32
        // Windows
        system("cls");
    #else
        // Mac / Linux
        system("clear");
    #endif
}


void draw(GameState &game) {
    // Buoc 0: Xoa man hinh
    clearScreen();
    
    // Buoc 1: Tao mang tam de ve
    char display[BOARD_HEIGHT][BOARD_WIDTH];
    
    // Buoc 2: Sao chep bang vao display
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (game.board[i][j] == 0) {
                display[i][j] = ' ';  // O trong
            } else {
                display[i][j] = '#';  // Khoi da dat
            }
        }
    }
    
    // Buoc 3: Ve khoi dang roi vao display
    // TODO: Hoan thanh phan nay
    /*
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            if (game.currentPiece.shape[i][j] == 1) {
                int boardX = game.currentPiece.x + j;
                int boardY = game.currentPiece.y + i;
                
                // Kiem tra trong pham vi
                if (boardY >= 0 && boardY < BOARD_HEIGHT &&
                    boardX >= 0 && boardX < BOARD_WIDTH) {
                    display[boardY][boardX] = game.currentPiece.symbol;
                }
            }
        }
    }
    */
    
    // Buoc 4: In giao dien ra man hinh
    // TODO: Hoan thanh phan nay
    
    // In tieu de
    cout << "\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║         TETRIS CONSOLE GAME          ║\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
    
    // In vien tren cua bang
    cout << "  +";
    for (int j = 0; j < BOARD_WIDTH * 2; j++) cout << "-";
    cout << "+     NEXT PIECE:\n";
    
    // In tung hang cua bang + thong tin ben phai
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        // In vien trai
        cout << "  |";
        
        // In noi dung hang
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (display[i][j] == ' ') {
                cout << "  ";      // O trong (2 ky tu)
            } else {
                cout << display[i][j] << " ";  // Khoi (ky tu + space)
            }
        }
        
        // In vien phai
        cout << "|";
        
        // TODO: In thong tin ben phai
        // Hang 1: +--------+ (vien tren Next Piece)
        // Hang 2-5: Hien thi nextPiece
        // Hang 6: +--------+ (vien duoi Next Piece)
        // Hang 8: SCORE: xxx
        // Hang 10: LEVEL: x
        // Hang 12: LINES: xxx
        // Hang 14: SPEED: xxxms
        // Hang 17-19: CONTROLS
        
        // Vi du:
        if (i == 1) {
            cout << "     +--------+";
        }
        else if (i >= 2 && i <= 5) {
            // TODO: Ve nextPiece
            cout << "     |";
            int row = i - 2;
            for (int j = 0; j < PIECE_SIZE; j++) {
                // TODO: Kiem tra va in nextPiece.shape[row][j]
                cout << "  ";  // Tam thoi in trong
            }
            cout << "|";
        }
        else if (i == 6) {
            cout << "     +--------+";
        }
        else if (i == 8) {
            cout << "     SCORE: " << game.score;
        }
        else if (i == 10) {
            cout << "     LEVEL: " << game.level;
        }
        else if (i == 12) {
            cout << "     LINES: " << game.linesCleared;
        }
        else if (i == 14) {
            cout << "     SPEED: " << game.currentSpeed << "ms";
        }
        else if (i == 17) {
            cout << "     CONTROLS:";
        }
        else if (i == 18) {
            cout << "     A/D - Move";
        }
        else if (i == 19) {
            cout << "     W   - Rotate";
        }
        
        cout << "\n";
    }
    
    // In vien duoi cua bang + huong dan
    cout << "  +";
    for (int j = 0; j < BOARD_WIDTH * 2; j++) cout << "-";
    cout << "+     S   - Soft Drop\n";
    cout << "                               SPACE - Hard Drop\n";
    cout << "                               Q     - Quit\n";
}


void drawGameOver(GameState &game) {
    // TODO: Hoan thanh ham nay
    
    clearScreen();
    
    cout << "\n\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║            GAME OVER!                ║\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
    
    // TODO: In thong tin cuoi game
    // cout << "       Final Score: " << game.score << "\n";
    // cout << "       Level: " << game.level << "\n";
    // cout << "       Lines Cleared: " << game.linesCleared << "\n\n";
    // cout << "       Press any key to exit...\n";
}
