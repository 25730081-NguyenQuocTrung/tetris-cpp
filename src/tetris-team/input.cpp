/*
 * THANH VIEN 5: XU LY INPUT & TICH HOP
 * File: input.cpp
 * 
 * LUU Y: File nay can xu ly cho ca Windows va Mac/Linux
 * Su dung #ifdef _WIN32 de phan biet he dieu hanh
 */

#include "input.h"

// Thu vien cho Windows
#ifdef _WIN32
    #include <conio.h>      // _kbhit(), _getch()
    #include <windows.h>    // Sleep(), GetTickCount()
#else
    // Thu vien cho Mac/Linux
    #include <termios.h>    // Thay doi che do terminal
    #include <unistd.h>     // usleep()
    #include <fcntl.h>      // fcntl() - file control
    #include <sys/time.h>   // gettimeofday()
    #include <cstdio>       // getchar(), ungetc()
#endif

// ===================== IMPLEMENT CAC HAM =====================

bool keyPressed() {
    #ifdef _WIN32
        // Windows: Don gian, chi can goi _kbhit()
        return _kbhit();
    #else
        // Mac/Linux: Phuc tap hon, can thay doi che do terminal
        
        // TODO: Hoan thanh phan nay
        // Tham khao code mau:
        
        /*
        struct termios oldt, newt;
        int ch;
        int oldf;
        
        // Luu cau hinh terminal cu
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        
        // Tat che do canonical va echo
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        
        // Chuyen sang non-blocking
        oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
        
        // Thu doc 1 ky tu
        ch = getchar();
        
        // Khoi phuc cau hinh terminal
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        
        // Kiem tra ket qua
        if (ch != EOF) {
            ungetc(ch, stdin);  // Tra lai ky tu vao buffer
            return true;
        }
        return false;
        */
        
        return false;  // Tam thoi tra ve false
    #endif
}


char getKey() {
    #ifdef _WIN32
        // Windows: Don gian, chi can goi _getch()
        return _getch();
    #else
        // Mac/Linux: Doc ky tu voi termios
        
        // TODO: Hoan thanh phan nay
        // Tham khao code mau:
        
        /*
        struct termios oldt, newt;
        char ch;
        
        // Luu va thay doi cau hinh terminal
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        
        // Doc 1 ky tu
        ch = getchar();
        
        // Khoi phuc cau hinh
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        
        return ch;
        */
        
        return '\0';  // Tam thoi tra ve ky tu rong
    #endif
}


void sleepMs(int ms) {
    #ifdef _WIN32
        // Windows: Dung Sleep() (chu S viet hoa)
        Sleep(ms);
    #else
        // Mac/Linux: Dung usleep() voi micro giay
        // 1 mili giay = 1000 micro giay
        usleep(ms * 1000);
    #endif
}


long long getCurrentTimeMs() {
    #ifdef _WIN32
        // Windows: Dung GetTickCount()
        return GetTickCount();
    #else
        // Mac/Linux: Dung gettimeofday()
        
        // TODO: Hoan thanh phan nay
        // Tham khao code mau:
        
        /*
        struct timeval tv;
        gettimeofday(&tv, NULL);
        
        // Doi sang mili giay
        // tv.tv_sec = giay, tv.tv_usec = micro giay
        return tv.tv_sec * 1000LL + tv.tv_usec / 1000;
        */
        
        return 0;  // Tam thoi tra ve 0
    #endif
}
