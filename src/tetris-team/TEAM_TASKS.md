# 📋 PHÂN CHIA CÔNG VIỆC - DỰ ÁN TETRIS CONSOLE

## 🎯 Tổng quan dự án

**Mục tiêu:** Xây dựng game Tetris chạy trên console bằng C++
**Số thành viên:** 5 người
**Thời gian đề xuất:** 2-3 tuần

---

## 🏗️ Kiến trúc tổng quan

```
┌─────────────────────────────────────────────────────────────────┐
│                         main.cpp                                │
│                    (Thành viên 5 tích hợp)                      │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────────┐  │
│  │   Member 1   │  │   Member 2   │  │      Member 3        │  │
│  │   Structs    │  │    Piece     │  │       Board          │  │
│  │   & Shapes   │  │  Movement    │  │     Management       │  │
│  └──────────────┘  └──────────────┘  └──────────────────────┘  │
│                                                                 │
│  ┌──────────────────────────────┐  ┌────────────────────────┐  │
│  │          Member 4            │  │       Member 5         │  │
│  │     Display & UI             │  │   Game Loop & Input    │  │
│  │                              │  │     Integration        │  │
│  └──────────────────────────────┘  └────────────────────────┘  │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

---

## 👥 PHÂN CHIA NHIỆM VỤ CHI TIẾT

---

## 🧑‍💻 THÀNH VIÊN 1: Cấu trúc dữ liệu & Hình dạng khối

### File cần tạo: `structs.h`

### Nhiệm vụ:
1. Định nghĩa các hằng số game
2. Tạo struct `Piece` (khối Tetris)
3. Tạo struct `GameState` (trạng thái game)
4. Định nghĩa 7 hình dạng khối Tetromino

### Code mẫu cần hoàn thành:

```cpp
// structs.h
#ifndef STRUCTS_H
#define STRUCTS_H

// ===================== HANG SO GAME =====================
const int BOARD_WIDTH = 10;    // Chieu rong bang (10 cot)
const int BOARD_HEIGHT = 20;   // Chieu cao bang (20 hang)
const int PIECE_SIZE = 4;      // Kich thuoc toi da cua 1 khoi (4x4)

// ===================== STRUCT PIECE =====================
// Dai dien cho 1 khoi Tetris dang roi
struct Piece {
    // TODO: Khai bao cac thanh phan
    // - shape[4][4]: ma tran hinh dang
    // - x, y: vi tri tren bang
    // - type: loai khoi (0-6)
    // - symbol: ky tu hien thi
};

// ===================== STRUCT GAMESTATE =====================
// Chua toan bo trang thai cua game
struct GameState {
    // TODO: Khai bao cac thanh phan
    // - board[20][10]: bang choi
    // - currentPiece: khoi dang roi
    // - nextPiece: khoi tiep theo
    // - score, level, linesCleared
    // - baseSpeed, currentSpeed
    // - gameOver: trang thai ket thuc
};

// ===================== HINH DANG 7 KHOI TETRIS =====================
// Moi khoi la ma tran 4x4
// I, O, T, S, Z, J, L
const int SHAPES[7][PIECE_SIZE][PIECE_SIZE] = {
    // TODO: Dinh nghia 7 hinh dang
    // Goi y: 1 = co o vuong, 0 = trong
    
    // I - Thanh dai
    // O - Hinh vuong  
    // T - Hinh chu T
    // S - Hinh chu S
    // Z - Hinh chu Z
    // J - Hinh chu J
    // L - Hinh chu L
};

// Ky tu hien thi cho moi loai khoi
const char PIECE_SYMBOLS[7] = {'I', 'O', 'T', 'S', 'Z', 'J', 'L'};

#endif
```

### Checklist hoàn thành:
- [ ] Định nghĩa đúng các hằng số
- [ ] Struct Piece có đủ các trường
- [ ] Struct GameState có đủ các trường
- [ ] 7 hình dạng khối được định nghĩa chính xác
- [ ] Test: Include vào file main.cpp không lỗi

### Độ khó: ⭐⭐ (Dễ - Phù hợp người mới)

---

## 🧑‍💻 THÀNH VIÊN 2: Xử lý khối Tetris (Piece)

### File cần tạo: `piece.h` và `piece.cpp`

### Nhiệm vụ:
1. Hàm tạo khối mới ngẫu nhiên
2. Hàm kiểm tra va chạm
3. Hàm xoay khối 90 độ
4. Các hàm di chuyển (trái, phải, xuống)
5. Hàm thả rơi nhanh (hard drop)

### Code mẫu cần hoàn thành:

```cpp
// piece.h
#ifndef PIECE_H
#define PIECE_H

#include "structs.h"

// Tao mot khoi moi ngau nhien
Piece createPiece();

// Kiem tra khoi co the dat o vi tri (newX, newY) khong
// Tra ve: true neu hop le, false neu va cham
bool canPlace(GameState &game, Piece &piece, int newX, int newY);

// Xoay khoi 90 do theo chieu kim dong ho
void rotatePiece(GameState &game);

// Di chuyen khoi sang trai
void moveLeft(GameState &game);

// Di chuyen khoi sang phai
void moveRight(GameState &game);

// Di chuyen khoi xuong duoi
// Tra ve: true neu thanh cong, false neu cham day
bool moveDown(GameState &game);

// Tha khoi roi thang xuong day (hard drop)
void hardDrop(GameState &game);

#endif
```

```cpp
// piece.cpp
#include "piece.h"
#include <cstdlib>

Piece createPiece() {
    Piece p;
    // TODO: 
    // 1. Chon ngau nhien type tu 0-6
    // 2. Gan symbol tuong ung
    // 3. Dat vi tri x = giua bang, y = 0
    // 4. Sao chep hinh dang tu SHAPES vao p.shape
    return p;
}

bool canPlace(GameState &game, Piece &piece, int newX, int newY) {
    // TODO:
    // Duyet qua tung o trong piece.shape
    // Neu shape[i][j] == 1:
    //   - Tinh vi tri tren bang: boardX = newX + j, boardY = newY + i
    //   - Kiem tra co ra ngoai bien khong
    //   - Kiem tra co trung voi khoi da dat khong
    // Tra ve false neu vi pham, true neu hop le
    return true;
}

void rotatePiece(GameState &game) {
    // TODO:
    // 1. Tao ban sao rotated cua currentPiece
    // 2. Xoay ma tran 90 do: rotated[i][j] = original[SIZE-1-j][i]
    // 3. Neu canPlace() == true thi cap nhat currentPiece
}

void moveLeft(GameState &game) {
    // TODO: Giam x neu canPlace cho phep
}

void moveRight(GameState &game) {
    // TODO: Tang x neu canPlace cho phep
}

bool moveDown(GameState &game) {
    // TODO: Tang y neu canPlace cho phep
    // Tra ve true/false
    return false;
}

void hardDrop(GameState &game) {
    // TODO: Goi moveDown lien tuc cho den khi tra ve false
    // Moi lan moveDown thanh cong, cong 2 diem
}
```

### Checklist hoàn thành:
- [ ] createPiece() tạo khối ngẫu nhiên đúng
- [ ] canPlace() phát hiện đúng va chạm biên
- [ ] canPlace() phát hiện đúng va chạm khối khác
- [ ] rotatePiece() xoay đúng chiều
- [ ] moveLeft/Right/Down hoạt động đúng
- [ ] hardDrop() rơi đến đáy

### Độ khó: ⭐⭐⭐ (Trung bình)

---

## 🧑‍💻 THÀNH VIÊN 3: Quản lý bảng chơi (Board)

### File cần tạo: `board.h` và `board.cpp`

### Nhiệm vụ:
1. Hàm khởi tạo game
2. Hàm đặt khối vào bảng
3. Hàm xóa hàng đầy (removeLines) - QUAN TRỌNG
4. Hàm cập nhật điểm và tốc độ
5. Hàm sinh khối mới

### Code mẫu cần hoàn thành:

```cpp
// board.h
#ifndef BOARD_H
#define BOARD_H

#include "structs.h"

// Khoi tao trang thai game ban dau
void initGame(GameState &game);

// Dat khoi hien tai vao bang (khi khoi da cham day)
void placePiece(GameState &game);

// Xoa cac hang da day
// Tra ve: so hang da xoa (0-4)
int removeLines(GameState &game);

// Cap nhat diem so va toc do sau khi xoa hang
void updateScoreAndSpeed(GameState &game, int linesRemoved);

// Sinh khoi moi (chuyen nextPiece -> currentPiece)
void spawnNewPiece(GameState &game);

#endif
```

```cpp
// board.cpp
#include "board.h"
#include "piece.h"

void initGame(GameState &game) {
    // TODO:
    // 1. Dat tat ca o trong board[][] = 0
    // 2. Khoi tao score = 0, level = 1, linesCleared = 0
    // 3. Dat baseSpeed = 500, currentSpeed = 500
    // 4. gameOver = false
    // 5. Goi createPiece() cho currentPiece va nextPiece
}

void placePiece(GameState &game) {
    // TODO:
    // Duyet qua currentPiece.shape
    // Neu shape[i][j] == 1:
    //   - Tinh boardX, boardY
    //   - Dat board[boardY][boardX] = type + 1
}

int removeLines(GameState &game) {
    int linesRemoved = 0;
    
    // TODO: THUAT TOAN QUAN TRONG
    // Duyet tu hang duoi len (i = HEIGHT-1 -> 0):
    //   1. Kiem tra hang i co day khong (tat ca o != 0)
    //   2. Neu day:
    //      - Tang linesRemoved
    //      - Di chuyen tat ca hang phia tren xuong 1 o
    //      - Xoa hang tren cung (dat = 0)
    //      - QUAN TRONG: Tang i len 1 de kiem tra lai hang hien tai
    //        (vi cac hang da dich xuong)
    
    return linesRemoved;
}

void updateScoreAndSpeed(GameState &game, int linesRemoved) {
    // TODO:
    // 1. Tinh diem: 1 hang = 100, 2 hang = 300, 3 hang = 500, 4 hang = 800
    //    Nhan voi level
    // 2. Cong vao linesCleared
    // 3. Cap nhat level = 1 + linesCleared / 10
    // 4. TANG TOC DO: currentSpeed = baseSpeed - (level-1) * 40
    //    Toi thieu 100ms
}

void spawnNewPiece(GameState &game) {
    // TODO:
    // 1. currentPiece = nextPiece
    // 2. nextPiece = createPiece()
    // 3. Kiem tra game over: neu !canPlace() thi gameOver = true
}
```

### Checklist hoàn thành:
- [ ] initGame() khởi tạo đúng tất cả giá trị
- [ ] placePiece() đặt khối vào đúng vị trí
- [ ] removeLines() xóa đúng các hàng đầy
- [ ] removeLines() xử lý đúng khi xóa nhiều hàng liên tiếp
- [ ] updateScoreAndSpeed() tính điểm đúng
- [ ] updateScoreAndSpeed() tăng tốc độ đúng
- [ ] spawnNewPiece() phát hiện game over

### Độ khó: ⭐⭐⭐⭐ (Khó - Thuật toán removeLines phức tạp)

---

## 🧑‍💻 THÀNH VIÊN 4: Hiển thị giao diện (Display)

### File cần tạo: `display.h` và `display.cpp`

### Nhiệm vụ:
1. Hàm xóa màn hình console
2. Hàm vẽ bảng chơi với khối đang rơi
3. Hàm vẽ thông tin (score, level, next piece)
4. Hàm vẽ màn hình Game Over

### Code mẫu cần hoàn thành:

```cpp
// display.h
#ifndef DISPLAY_H
#define DISPLAY_H

#include "structs.h"

// Xoa man hinh console
void clearScreen();

// Ve toan bo giao dien game
void draw(GameState &game);

// Ve man hinh game over
void drawGameOver(GameState &game);

#endif
```

```cpp
// display.cpp
#include "display.h"
#include <iostream>
#include <cstdlib>

using namespace std;

void clearScreen() {
    // TODO: Dung system("cls") tren Windows
    //       Dung system("clear") tren Mac/Linux
    // Goi y: Dung #ifdef _WIN32 de phan biet
}

void draw(GameState &game) {
    clearScreen();
    
    // TODO: Thuat toan ve
    // 1. Tao mang display[HEIGHT][WIDTH] = ' '
    // 2. Sao chep board vao display (0 -> ' ', khac 0 -> '#')
    // 3. Ve khoi dang roi vao display (dung currentPiece.symbol)
    // 4. In ra man hinh:
    
    /*
    Giao dien mau:
    
      ╔══════════════════════════════════════╗
      ║         TETRIS CONSOLE GAME          ║
      ╚══════════════════════════════════════╝

      +--------------------+     NEXT PIECE:
      |                    |     +--------+
      |                    |     |  T T   |
      |                    |     |    T   |
      |       T T T        |     |        |
      |         T          |     |        |
      |                    |     +--------+
      |                    |
      |        # #         |     SCORE: 500
      |      # # # #       |
      |    # # # # # #     |     LEVEL: 2
      +--------------------+
                                 LINES: 5
      CONTROLS:
      A/D - Move                 SPEED: 420ms
      W   - Rotate
      S   - Soft Drop
      SPACE - Hard Drop
      Q     - Quit
    */
}

void drawGameOver(GameState &game) {
    clearScreen();
    
    // TODO: In thong bao Game Over
    // Hien thi: Final Score, Level, Lines Cleared
    // Thong bao: Press any key to exit
}
```

### Checklist hoàn thành:
- [ ] clearScreen() hoạt động trên Mac/Linux
- [ ] draw() vẽ đúng viền bảng
- [ ] draw() vẽ đúng các khối đã đặt
- [ ] draw() vẽ đúng khối đang rơi
- [ ] draw() hiển thị đúng Next Piece
- [ ] draw() hiển thị đúng Score, Level, Lines, Speed
- [ ] drawGameOver() hiển thị đẹp

### Độ khó: ⭐⭐⭐ (Trung bình - Cần kiên nhẫn căn chỉnh)

---

## 🧑‍💻 THÀNH VIÊN 5: Vòng lặp game & Tích hợp (Game Loop)

### File cần tạo: `input.h`, `input.cpp` và `main.cpp`

### Nhiệm vụ:
1. Các hàm đọc phím (non-blocking)
2. Hàm sleep và lấy thời gian
3. Vòng lặp game chính
4. Tích hợp tất cả các module
5. **TRƯỞNG NHÓM:** Review và ghép code của các thành viên

### Code mẫu cần hoàn thành:

```cpp
// input.h
#ifndef INPUT_H
#define INPUT_H

// Kiem tra co phim duoc nhan khong (khong chan chuong trinh)
bool keyPressed();

// Doc phim da nhan
char getKey();

// Dung chuong trinh trong ms mili giay
void sleepMs(int ms);

// Lay thoi gian hien tai (milliseconds)
long long getCurrentTimeMs();

#endif
```

```cpp
// input.cpp
#include "input.h"

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/time.h>
#endif

// TODO: Implement cac ham cho ca Windows va Mac/Linux
// Tham khao code mau trong file tetris.cpp goc

bool keyPressed() {
    #ifdef _WIN32
        return _kbhit();
    #else
        // TODO: Implement cho Mac/Linux
        // Dung termios de chuyen sang non-blocking mode
    #endif
}

char getKey() {
    #ifdef _WIN32
        return _getch();
    #else
        // TODO: Implement cho Mac/Linux
    #endif
}

void sleepMs(int ms) {
    #ifdef _WIN32
        Sleep(ms);
    #else
        usleep(ms * 1000);
    #endif
}

long long getCurrentTimeMs() {
    #ifdef _WIN32
        return GetTickCount();
    #else
        // TODO: Dung gettimeofday()
    #endif
}
```

```cpp
// main.cpp
#include <iostream>
#include <ctime>
#include "structs.h"
#include "piece.h"
#include "board.h"
#include "display.h"
#include "input.h"

using namespace std;

void gameLoop(GameState &game) {
    long long lastFallTime = getCurrentTimeMs();
    
    while (!game.gameOver) {
        // TODO:
        // 1. Goi draw() de ve man hinh
        
        // 2. Xu ly input neu co phim nhan:
        //    - 'a'/'A': moveLeft()
        //    - 'd'/'D': moveRight()
        //    - 'w'/'W': rotatePiece()
        //    - 's'/'S': moveDown() + cong 1 diem
        //    - ' ' (space): hardDrop()
        //    - 'q'/'Q': gameOver = true
        //    - Xu ly phim mui ten cho Mac/Linux (ESC sequence)
        
        // 3. Tu dong roi xuong:
        //    - Neu da qua currentSpeed ms thi goi moveDown()
        //    - Neu moveDown() tra ve false:
        //      + placePiece()
        //      + removeLines()
        //      + updateScoreAndSpeed()
        //      + spawnNewPiece()
        
        // 4. sleepMs(30) de giam tai CPU
    }
}

int main() {
    // Khoi tao random seed
    srand(time(NULL));
    
    // Tao va khoi tao game
    GameState game;
    initGame(game);
    
    // Chay game
    gameLoop(game);
    
    // Hien thi ket qua
    drawGameOver(game);
    getKey();
    
    return 0;
}
```

### Checklist hoàn thành:
- [ ] keyPressed() không block chương trình
- [ ] getKey() đọc đúng phím
- [ ] Arrow keys hoạt động trên Mac
- [ ] Game loop chạy mượt
- [ ] Khối tự động rơi đúng tốc độ
- [ ] Tất cả điều khiển hoạt động
- [ ] Tích hợp thành công tất cả module

### Độ khó: ⭐⭐⭐⭐ (Khó - Cần hiểu tổng thể + Debug)

---

## 📁 Cấu trúc thư mục dự án

```
tetris/
├── structs.h        (Thành viên 1)
├── piece.h          (Thành viên 2)
├── piece.cpp        (Thành viên 2)
├── board.h          (Thành viên 3)
├── board.cpp        (Thành viên 3)
├── display.h        (Thành viên 4)
├── display.cpp      (Thành viên 4)
├── input.h          (Thành viên 5)
├── input.cpp        (Thành viên 5)
├── main.cpp         (Thành viên 5)
├── Makefile         (Thành viên 5)
└── README.md        (Cả nhóm)
```

---

## 🔧 Makefile (Thành viên 5 tạo)

```makefile
# Makefile cho du an Tetris

CXX = g++
CXXFLAGS = -std=c++11 -Wall

# Cac file object
OBJS = piece.o board.o display.o input.o main.o

# Target chinh
tetris: $(OBJS)
	$(CXX) $(CXXFLAGS) -o tetris $(OBJS)

# Cac file object
piece.o: piece.cpp piece.h structs.h
	$(CXX) $(CXXFLAGS) -c piece.cpp

board.o: board.cpp board.h structs.h piece.h
	$(CXX) $(CXXFLAGS) -c board.cpp

display.o: display.cpp display.h structs.h
	$(CXX) $(CXXFLAGS) -c display.cpp

input.o: input.cpp input.h
	$(CXX) $(CXXFLAGS) -c input.cpp

main.o: main.cpp structs.h piece.h board.h display.h input.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# Xoa file tam
clean:
	rm -f *.o tetris

# Chay game
run: tetris
	./tetris
```

**Cách sử dụng:**
```bash
make        # Bien dich
make run    # Chay game
make clean  # Xoa file tam
```

---

## 📅 Timeline đề xuất (2 tuần)

### Tuần 1:
| Ngày | Công việc |
|------|-----------|
| 1-2 | Tất cả đọc hiểu code mẫu + Họp phân công |
| 3-4 | Thành viên 1 hoàn thành structs.h |
| 5-7 | Thành viên 2, 3, 4 code song song |

### Tuần 2:
| Ngày | Công việc |
|------|-----------|
| 8-9 | Thành viên 5 bắt đầu tích hợp |
| 10-11 | Test và fix bugs |
| 12-13 | Hoàn thiện + Viết báo cáo |
| 14 | Nộp bài |

---

## 🔗 Thứ tự phụ thuộc

```
structs.h (TV1)
    ↓
    ├── piece.h/cpp (TV2) ──┐
    ├── board.h/cpp (TV3) ──┼── main.cpp (TV5)
    ├── display.h/cpp (TV4)─┘
    └── input.h/cpp (TV5) ──┘
```

**Quan trọng:** 
- Thành viên 1 cần hoàn thành **TRƯỚC** để các thành viên khác có thể bắt đầu
- Thành viên 2, 3, 4 có thể làm **SONG SONG**
- Thành viên 5 bắt đầu tích hợp khi có ít nhất 2 module hoàn thành

---

## ✅ Quy tắc làm việc nhóm

1. **Commit thường xuyên** lên Git (nếu dùng)
2. **Không sửa file của người khác** mà không thông báo
3. **Test kỹ module của mình** trước khi báo hoàn thành
4. **Họp online 2 lần/tuần** để cập nhật tiến độ
5. **Đặt tên biến/hàm tiếng Anh** có ý nghĩa

---

## 🎁 Bonus: Tính năng mở rộng (nếu còn thời gian)

- [ ] Thêm màu sắc (dùng ANSI color codes)
- [ ] Lưu High Score vào file
- [ ] Thêm âm thanh (beep)
- [ ] Pause/Resume game
- [ ] Ghost piece (hiển thị vị trí rơi)

---

**Chúc các bạn hoàn thành dự án thành công! 🎮**
