/*
 * THANH VIEN 5: XU LY INPUT & TICH HOP
 * File: input.h
 * 
 * Nhiem vu:
 * - Doc phim tu ban phim (non-blocking)
 * - Ham sleep va lay thoi gian
 * - Ho tro ca Windows va Mac/Linux
 */

#ifndef INPUT_H
#define INPUT_H

// ===================== KHAI BAO HAM =====================

/*
 * Kiem tra xem co phim nao duoc nhan khong
 * 
 * QUAN TRONG: Ham nay khong duoc chan (block) chuong trinh!
 * - Neu co phim -> tra ve true
 * - Neu khong co phim -> tra ve false ngay lap tuc
 * 
 * Tren Windows: Dung _kbhit()
 * Tren Mac/Linux: Dung termios de chuyen terminal sang non-blocking mode
 */
bool keyPressed();


/*
 * Doc phim da duoc nhan
 * 
 * Goi ham nay sau khi keyPressed() tra ve true
 * 
 * Tren Windows: Dung _getch()
 * Tren Mac/Linux: Dung getchar() voi termios
 */
char getKey();


/*
 * Tam dung chuong trinh trong mot khoang thoi gian
 * 
 * Tham so: ms - so mili giay can dung
 * 
 * Tren Windows: Dung Sleep(ms)
 * Tren Mac/Linux: Dung usleep(ms * 1000)
 */
void sleepMs(int ms);


/*
 * Lay thoi gian hien tai tinh bang mili giay
 * 
 * Dung de tinh thoi gian giua cac lan khoi roi xuong
 * 
 * Tren Windows: Dung GetTickCount()
 * Tren Mac/Linux: Dung gettimeofday()
 * 
 * Tra ve: So mili giay tu mot thoi diem co dinh
 */
long long getCurrentTimeMs();

#endif
