/*
 * THANH VIEN 3: QUAN LY BANG CHOI
 * File: board.cpp
 */

#include "board.h"
#include "piece.h"  // Can createPiece() va canPlace()

// ===================== IMPLEMENT CAC HAM =====================

void initGame(GameState &game) {
    // TODO: Hoan thanh ham nay
    
    // Buoc 1: Xoa bang choi (dat tat ca = 0)
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            // TODO: game.board[i][j] = ???
        }
    }
    
    // Buoc 2: Khoi tao cac gia tri
    // TODO:
    // game.score = ???
    // game.level = ???
    // game.linesCleared = ???
    // game.baseSpeed = ???
    // game.currentSpeed = ???
    // game.gameOver = ???
    
    // Buoc 3: Tao khoi dau tien va khoi tiep theo
    // TODO:
    // game.currentPiece = createPiece();
    // game.nextPiece = createPiece();
}


void placePiece(GameState &game) {
    // TODO: Hoan thanh ham nay
    
    // Duyet qua ma tran 4x4 cua khoi hien tai
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            // Chi xu ly cac o co gia tri 1
            if (game.currentPiece.shape[i][j] == 1) {
                // Tinh vi tri tren bang
                int boardX = game.currentPiece.x + j;
                int boardY = game.currentPiece.y + i;
                
                // Kiem tra trong pham vi bang
                if (boardY >= 0 && boardY < BOARD_HEIGHT &&
                    boardX >= 0 && boardX < BOARD_WIDTH) {
                    // TODO: Dat gia tri vao bang
                    // game.board[boardY][boardX] = ???
                    // Goi y: Dung type + 1 de phan biet voi o trong
                }
            }
        }
    }
}


int removeLines(GameState &game) {
    int linesRemoved = 0;
    
    // TODO: THUAT TOAN XOA HANG - PHAN KHO NHAT!
    
    // Duyet tu hang duoi len
    for (int i = BOARD_HEIGHT - 1; i >= 0; i--) {
        
        // Buoc 1: Kiem tra hang i co day khong
        bool fullLine = true;
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (game.board[i][j] == 0) {
                fullLine = false;
                break;
            }
        }
        
        // Buoc 2: Neu hang day, thuc hien xoa
        if (fullLine) {
            // TODO: Tang dem
            // linesRemoved++;
            
            // TODO: Di chuyen cac hang phia tren xuong
            // Vong for tu k = i xuong k > 0
            // Sao chep hang k-1 xuong hang k
            /*
            for (int k = i; k > 0; k--) {
                for (int j = 0; j < BOARD_WIDTH; j++) {
                    game.board[k][j] = game.board[k - 1][j];
                }
            }
            */
            
            // TODO: Xoa hang tren cung
            /*
            for (int j = 0; j < BOARD_WIDTH; j++) {
                game.board[0][j] = 0;
            }
            */
            
            // TODO: QUAN TRONG - Kiem tra lai hang hien tai
            // Vi cac hang da dich xuong, can kiem tra lai hang i
            // i++;
        }
    }
    
    return linesRemoved;
}


void updateScoreAndSpeed(GameState &game, int linesRemoved) {
    // Khong lam gi neu khong xoa hang nao
    if (linesRemoved == 0) return;
    
    // TODO: Hoan thanh ham nay
    
    // Buoc 1: Tinh diem
    // Bang diem: 1 hang = 100, 2 hang = 300, 3 hang = 500, 4 hang = 800
    int points[] = {0, 100, 300, 500, 800};
    // TODO: game.score += points[linesRemoved] * game.level;
    
    // Buoc 2: Cong vao tong so hang da xoa
    // TODO: game.linesCleared += linesRemoved;
    
    // Buoc 3: Cap nhat level (moi 10 hang tang 1 level)
    // TODO: game.level = 1 + game.linesCleared / 10;
    
    // Buoc 4: TANG TOC DO - Giam currentSpeed
    // Cong thuc: currentSpeed = baseSpeed - (level - 1) * 40
    // Toi thieu la 100ms
    /*
    game.currentSpeed = game.baseSpeed - (game.level - 1) * 40;
    if (game.currentSpeed < 100) {
        game.currentSpeed = 100;
    }
    */
}


void spawnNewPiece(GameState &game) {
    // TODO: Hoan thanh ham nay
    
    // Buoc 1: Chuyen nextPiece sang currentPiece
    // game.currentPiece = game.nextPiece;
    
    // Buoc 2: Tao khoi moi cho nextPiece
    // game.nextPiece = createPiece();
    
    // Buoc 3: Kiem tra game over
    // Neu khoi moi khong the dat duoc -> game over
    /*
    if (!canPlace(game, game.currentPiece, 
                  game.currentPiece.x, game.currentPiece.y)) {
        game.gameOver = true;
    }
    */
}
