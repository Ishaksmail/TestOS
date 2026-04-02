#include "screen.h"
#include "io.h"

static Cursor cursor = {0, 0};

// تحديث مؤشر VGA الحقيقي
void updateHardwareCursor() {
    unsigned short pos = cursor.row * VGA_WIDTH + cursor.col;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));

    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

// ضبط المؤشر
void setCursor(int row, int col) {
    if (row < 0) row = 0;
    if (row >= VGA_HEIGHT) row = VGA_HEIGHT - 1;
    if (col < 0) col = 0;
    if (col >= VGA_WIDTH) col = VGA_WIDTH - 1;

    cursor.row = row;
    cursor.col = col;

    updateHardwareCursor();
}

Cursor getCursor() {
    return cursor;
}

void clearScreen() {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_ADDR[i * 2]     = ' ';
        VGA_ADDR[i * 2 + 1] = 0x07;
    }
    setCursor(0, 0);
}

// طباعة حرف واحد
void printChar(char c, uint8_t style) {
    Cursor cur = cursor;

    if (c == '\n') {
        cur.row++;
        cur.col = 0;
    } else {
        int offset = (cur.row * VGA_WIDTH + cur.col) * 2;
        VGA_ADDR[offset]     = c;
        VGA_ADDR[offset + 1] = style;

        cur.col++;
        if (cur.col >= VGA_WIDTH) {
            cur.col = 0;
            cur.row++;
        }
    }

    // Scroll
    if (cur.row >= VGA_HEIGHT) {
        for (int r = 1; r < VGA_HEIGHT; r++) {
            for (int c = 0; c < VGA_WIDTH; c++) {
                int from = (r * VGA_WIDTH + c) * 2;
                int to   = ((r - 1) * VGA_WIDTH + c) * 2;
                VGA_ADDR[to]     = VGA_ADDR[from];
                VGA_ADDR[to + 1] = VGA_ADDR[from + 1];
            }
        }

        for (int c = 0; c < VGA_WIDTH; c++) {
            int idx = ((VGA_HEIGHT - 1) * VGA_WIDTH + c) * 2;
            VGA_ADDR[idx]     = ' ';
            VGA_ADDR[idx + 1] = 0x07;
        }

        cur.row = VGA_HEIGHT - 1;
    }

    setCursor(cur.row, cur.col);
}

// طباعة نص
void print(char *str, uint8_t style) {
    for (int i = 0; str[i]; i++) {
        printChar(str[i], style);
    }
}

// طباعة مع سطر جديد
void printLn(char *str, uint8_t style) {
    print(str, style);
    printChar('\n', style);
}

// طباعة في مكان محدد
void printAt(char *str, uint8_t style, int row, int col) {
    Cursor saved = cursor;
    setCursor(row, col);
    print(str, style);
    setCursor(saved.row, saved.col);
}
