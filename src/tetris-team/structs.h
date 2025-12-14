/*
 * THANH VIEN 1: CAU TRUC DU LIEU & HINH DANG KHOI
 * File: structs.h
 * 
 * Nhiem vu:
 * - Dinh nghia cac hang so game
 * - Tao struct Piece va GameState
 * - Dinh nghia 7 hinh dang khoi Tetromino
 */

#ifndef STRUCTS_H
#define STRUCTS_H

// ===================== HANG SO GAME =====================
// TODO: Dinh nghia cac hang so
const int BOARD_WIDTH = 10;    // Chieu rong bang (10 cot)
const int BOARD_HEIGHT = 20;   // Chieu cao bang (20 hang)
const int PIECE_SIZE = 4;      // Kich thuoc toi da cua 1 khoi (4x4)


// ===================== STRUCT PIECE =====================
/*
 * Dai dien cho 1 khoi Tetris (Tetromino)
 * 
 * Gom co:
 * - shape[4][4]: Ma tran 4x4 chua hinh dang khoi
 *                1 = co o vuong, 0 = trong
 * - x, y: Vi tri cua khoi tren bang choi
 * - type: Loai khoi (0-6 tuong ung I, O, T, S, Z, J, L)
 * - symbol: Ky tu de hien thi khoi tren man hinh
 */
struct Piece {
    // TODO: Khai bao cac thanh phan cua struct
    
};


// ===================== STRUCT GAMESTATE =====================
/*
 * Chua toan bo trang thai cua game
 * 
 * Gom co:
 * - board[20][10]: Bang choi chinh
 *                  0 = o trong, 1-7 = co khoi (theo type+1)
 * - currentPiece: Khoi dang roi xuong
 * - nextPiece: Khoi se xuat hien tiep theo
 * - score: Diem so hien tai
 * - level: Cap do hien tai (tang moi 10 hang)
 * - linesCleared: Tong so hang da xoa
 * - baseSpeed: Toc do co ban (500ms)
 * - currentSpeed: Toc do hien tai (giam dan theo level)
 * - gameOver: true neu game ket thuc
 */
struct GameState {
    // TODO: Khai bao cac thanh phan cua struct
    
};


// ===================== HINH DANG 7 KHOI TETRIS =====================
/*
 * Moi khoi duoc bieu dien bang ma tran 4x4
 * 1 = co o vuong, 0 = o trong
 * 
 * 7 loai khoi:
 * 
 * I - Thanh dai:     O - Hinh vuong:    T - Hinh chu T:
 *     . . . .            . . . .            . . . .
 *     I I I I            . O O .            T T T .
 *     . . . .            . O O .            . T . .
 *     . . . .            . . . .            . . . .
 * 
 * S - Hinh chu S:    Z - Hinh chu Z:    J - Hinh chu J:
 *     . . . .            . . . .            . . . .
 *     . S S .            Z Z . .            J J J .
 *     S S . .            . Z Z .            . . J .
 *     . . . .            . . . .            . . . .
 * 
 * L - Hinh chu L:
 *     . . . .
 *     L L L .
 *     L . . .
 *     . . . .
 */
const int SHAPES[7][PIECE_SIZE][PIECE_SIZE] = {
    // TODO: Dinh nghia 7 hinh dang
    // Luu y: Thu tu la I, O, T, S, Z, J, L
    
    // I - Thanh dai
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    
    // O - Hinh vuong
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    
    // T - Hinh chu T
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    
    // S - Hinh chu S
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    
    // Z - Hinh chu Z
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    
    // J - Hinh chu J
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    
    // L - Hinh chu L
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},  // TODO: Sua lai cho dung
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }
};

// Ky tu hien thi cho moi loai khoi
const char PIECE_SYMBOLS[7] = {'I', 'O', 'T', 'S', 'Z', 'J', 'L'};

#endif
