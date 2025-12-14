/*
 * THANH VIEN 4: HIEN THI GIAO DIEN
 * File: display.h
 * 
 * Nhiem vu:
 * - Xoa man hinh console
 * - Ve bang choi va khoi dang roi
 * - Hien thi thong tin game (score, level, next piece)
 * - Ve man hinh Game Over
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include "structs.h"

// ===================== KHAI BAO HAM =====================

/*
 * Xoa man hinh console
 * 
 * Tren Windows: Dung system("cls")
 * Tren Mac/Linux: Dung system("clear")
 * 
 * Su dung #ifdef _WIN32 de phan biet he dieu hanh
 */
void clearScreen();


/*
 * Ve toan bo giao dien game
 * 
 * Giao dien gom:
 * 1. Tieu de game
 * 2. Bang choi voi vien
 * 3. Khoi dang roi
 * 4. Khoi tiep theo (Next Piece)
 * 5. Thong tin: Score, Level, Lines, Speed
 * 6. Huong dan dieu khien
 * 
 * Thuat toan ve:
 * 1. Tao mang tam display[HEIGHT][WIDTH]
 * 2. Sao chep board vao display:
 *    - 0 -> ' ' (trong)
 *    - != 0 -> '#' (khoi da dat)
 * 3. Ve khoi dang roi vao display:
 *    - Dung currentPiece.symbol
 * 4. In ra man hinh theo dinh dang
 */
void draw(GameState &game);


/*
 * Ve man hinh Game Over
 * 
 * Hien thi:
 * - Thong bao "GAME OVER"
 * - Diem so cuoi cung
 * - Level dat duoc
 * - So hang da xoa
 * - Huong dan thoat
 */
void drawGameOver(GameState &game);

#endif
