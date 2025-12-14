/*
 * THANH VIEN 3: QUAN LY BANG CHOI
 * File: board.h
 * 
 * Nhiem vu:
 * - Khoi tao game
 * - Dat khoi vao bang
 * - Xoa hang day (QUAN TRONG!)
 * - Cap nhat diem va toc do
 */

#ifndef BOARD_H
#define BOARD_H

#include "structs.h"

// ===================== KHAI BAO HAM =====================

/*
 * Khoi tao trang thai game ban dau
 * 
 * Cong viec:
 * 1. Dat tat ca o trong board[][] = 0
 * 2. Khoi tao score = 0, level = 1, linesCleared = 0
 * 3. Dat baseSpeed = 500, currentSpeed = 500
 * 4. gameOver = false
 * 5. Tao currentPiece va nextPiece bang createPiece()
 * 
 * Luu y: Can goi srand(time(NULL)) truoc khi goi ham nay
 */
void initGame(GameState &game);


/*
 * Dat khoi hien tai vao bang
 * 
 * Duoc goi khi khoi da cham day hoac khoi khac
 * 
 * Cong viec:
 * - Duyet qua currentPiece.shape
 * - Voi moi o co gia tri 1:
 *   + Tinh boardX = currentPiece.x + j
 *   + Tinh boardY = currentPiece.y + i
 *   + Dat board[boardY][boardX] = currentPiece.type + 1
 *     (Cong 1 de phan biet voi o trong = 0)
 */
void placePiece(GameState &game);


/*
 * Xoa cac hang da day - HAM QUAN TRONG NHAT!
 * 
 * Thuat toan:
 * 1. Duyet tu hang duoi len (i = BOARD_HEIGHT - 1 den 0)
 * 2. Voi moi hang, kiem tra xem co day khong:
 *    - Hang day = tat ca cac o deu != 0
 * 3. Neu hang day:
 *    a. Tang bien dem linesRemoved
 *    b. Di chuyen tat ca hang phia tren xuong 1 o:
 *       - Vong for tu k = i xuong k > 0
 *       - board[k][j] = board[k-1][j]
 *    c. Xoa hang tren cung (dat = 0)
 *    d. QUAN TRONG: Tang i len 1 (i++) de kiem tra lai
 *       hang hien tai (vi cac hang da dich xuong)
 * 
 * Tra ve: So hang da xoa (0-4)
 */
int removeLines(GameState &game);


/*
 * Cap nhat diem so va toc do sau khi xoa hang
 * 
 * Cong viec:
 * 1. Tinh diem dua tren so hang xoa:
 *    - 1 hang: 100 diem
 *    - 2 hang: 300 diem
 *    - 3 hang: 500 diem
 *    - 4 hang: 800 diem (Tetris!)
 *    - Nhan voi level hien tai
 * 
 * 2. Cong vao linesCleared
 * 
 * 3. Cap nhat level:
 *    - level = 1 + linesCleared / 10
 *    - Moi 10 hang tang 1 level
 * 
 * 4. TANG TOC DO (giam thoi gian delay):
 *    - currentSpeed = baseSpeed - (level - 1) * 40
 *    - Toi thieu 100ms (khong giam duoi 100)
 */
void updateScoreAndSpeed(GameState &game, int linesRemoved);


/*
 * Sinh khoi moi sau khi dat khoi cu
 * 
 * Cong viec:
 * 1. Chuyen nextPiece sang currentPiece
 * 2. Tao nextPiece moi bang createPiece()
 * 3. Kiem tra game over:
 *    - Neu canPlace() tra ve false -> gameOver = true
 *    (Khoi moi khong the dat duoc = game over)
 */
void spawnNewPiece(GameState &game);

#endif
