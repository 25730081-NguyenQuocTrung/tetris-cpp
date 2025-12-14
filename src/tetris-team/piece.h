/*
 * THANH VIEN 2: XU LY KHOI TETRIS
 * File: piece.h
 * 
 * Nhiem vu:
 * - Tao khoi moi ngau nhien
 * - Kiem tra va cham
 * - Xoay khoi
 * - Di chuyen khoi
 */

#ifndef PIECE_H
#define PIECE_H

#include "structs.h"

// ===================== KHAI BAO HAM =====================

/*
 * Tao mot khoi Tetris moi ngau nhien
 * 
 * Cong viec:
 * 1. Chon ngau nhien type tu 0-6 (dung rand() % 7)
 * 2. Gan symbol tu mang PIECE_SYMBOLS
 * 3. Dat vi tri ban dau: x = giua bang, y = 0 (dinh)
 * 4. Sao chep hinh dang tu SHAPES vao piece.shape
 * 
 * Tra ve: Piece moi
 */
Piece createPiece();


/*
 * Kiem tra khoi co the dat o vi tri (newX, newY) khong
 * 
 * Cong viec:
 * - Duyet qua tung o trong piece.shape (4x4)
 * - Voi moi o co gia tri 1:
 *   + Tinh vi tri thuc tren bang: boardX = newX + j, boardY = newY + i
 *   + Kiem tra ra ngoai bien trai/phai (boardX < 0 hoac >= WIDTH)
 *   + Kiem tra ra ngoai bien tren/duoi (boardY < 0 hoac >= HEIGHT)
 *   + Kiem tra trung voi khoi da dat (board[boardY][boardX] != 0)
 * 
 * Tham so:
 * - game: Trang thai game hien tai
 * - piece: Khoi can kiem tra
 * - newX, newY: Vi tri muon dat
 * 
 * Tra ve: true neu hop le, false neu va cham
 */
bool canPlace(GameState &game, Piece &piece, int newX, int newY);


/*
 * Xoay khoi 90 do theo chieu kim dong ho
 * 
 * Cong thuc xoay ma tran:
 *   rotated[i][j] = original[SIZE - 1 - j][i]
 * 
 * Cong viec:
 * 1. Tao ban sao cua currentPiece
 * 2. Ap dung cong thuc xoay
 * 3. Kiem tra bang canPlace()
 * 4. Neu hop le thi cap nhat currentPiece
 * 
 * Tham so:
 * - game: Trang thai game (se thay doi currentPiece)
 */
void rotatePiece(GameState &game);


/*
 * Di chuyen khoi sang trai 1 o
 * 
 * Cong viec:
 * - Goi canPlace() voi x - 1
 * - Neu hop le thi giam currentPiece.x
 */
void moveLeft(GameState &game);


/*
 * Di chuyen khoi sang phai 1 o
 * 
 * Cong viec:
 * - Goi canPlace() voi x + 1
 * - Neu hop le thi tang currentPiece.x
 */
void moveRight(GameState &game);


/*
 * Di chuyen khoi xuong duoi 1 o
 * 
 * Cong viec:
 * - Goi canPlace() voi y + 1
 * - Neu hop le thi tang currentPiece.y
 * 
 * Tra ve: true neu di chuyen thanh cong, false neu da cham day
 */
bool moveDown(GameState &game);


/*
 * Tha khoi roi thang xuong day (Hard Drop)
 * 
 * Cong viec:
 * - Goi moveDown() lien tuc cho den khi tra ve false
 * - Moi lan moveDown thanh cong, cong 2 diem vao score
 */
void hardDrop(GameState &game);

#endif
