/*
 * THANH VIEN 2: XU LY KHOI TETRIS
 * File: piece.cpp
 */

#include "piece.h"
#include <cstdlib>  // Cho rand()

// ===================== IMPLEMENT CAC HAM =====================

Piece createPiece() {
    Piece p;
    
    // TODO: Hoan thanh ham nay
    // Buoc 1: Chon ngau nhien loai khoi (0-6)
    // p.type = ???
    
    // Buoc 2: Lay ky tu tuong ung
    // p.symbol = ???
    
    // Buoc 3: Dat vi tri ban dau (giua bang, tren cung)
    // p.x = ???  // Goi y: BOARD_WIDTH / 2 - 2
    // p.y = ???  // Goi y: 0
    
    // Buoc 4: Sao chep hinh dang tu SHAPES vao p.shape
    // Dung 2 vong for de sao chep
    
    return p;
}


bool canPlace(GameState &game, Piece &piece, int newX, int newY) {
    // TODO: Hoan thanh ham nay
    
    // Duyet qua ma tran 4x4 cua khoi
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            // Chi kiem tra cac o co gia tri 1
            if (piece.shape[i][j] == 1) {
                // Tinh vi tri thuc tren bang
                int boardX = newX + j;
                int boardY = newY + i;
                
                // TODO: Kiem tra ra ngoai bien trai/phai
                // if (boardX < 0 || boardX >= BOARD_WIDTH) return false;
                
                // TODO: Kiem tra ra ngoai bien tren/duoi
                // if (boardY < 0 || boardY >= BOARD_HEIGHT) return false;
                
                // TODO: Kiem tra trung voi khoi da dat
                // if (game.board[boardY][boardX] != 0) return false;
            }
        }
    }
    
    return true;  // Khong co va cham
}


void rotatePiece(GameState &game) {
    // TODO: Hoan thanh ham nay
    
    // Buoc 1: Tao ban sao cua khoi hien tai
    Piece rotated = game.currentPiece;
    
    // Buoc 2: Xoay ma tran 90 do
    // Cong thuc: rotated[i][j] = original[SIZE - 1 - j][i]
    for (int i = 0; i < PIECE_SIZE; i++) {
        for (int j = 0; j < PIECE_SIZE; j++) {
            // TODO: Ap dung cong thuc xoay
            // rotated.shape[i][j] = ???
        }
    }
    
    // Buoc 3: Kiem tra va cap nhat neu hop le
    // TODO: Dung canPlace() de kiem tra
    // Neu hop le thi: game.currentPiece = rotated;
}


void moveLeft(GameState &game) {
    // TODO: Hoan thanh ham nay
    // Goi y: Kiem tra canPlace voi x - 1
}


void moveRight(GameState &game) {
    // TODO: Hoan thanh ham nay
    // Goi y: Kiem tra canPlace voi x + 1
}


bool moveDown(GameState &game) {
    // TODO: Hoan thanh ham nay
    // Goi y: Kiem tra canPlace voi y + 1
    // Tra ve true neu di chuyen duoc, false neu khong
    
    return false;
}


void hardDrop(GameState &game) {
    // TODO: Hoan thanh ham nay
    // Goi y: Dung vong while de goi moveDown lien tuc
    // Moi lan moveDown thanh cong thi cong 2 diem
    
    /*
    while (moveDown(game)) {
        game.score += 2;
    }
    */
}
