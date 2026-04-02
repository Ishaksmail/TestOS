#ifndef SCREEN_H
#define SCREEN_H

#include <stdint.h>

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_ADDR   ((volatile uint8_t*)0xB8000)

typedef struct {
    int row;
    int col;
} Cursor;

void clearScreen();
void printChar(char c, uint8_t style);
void print(char *str, uint8_t style);
void printLn(char *str, uint8_t style);
void printAt(char *str, uint8_t style, int row, int col);

void setCursor(int row, int col);
Cursor getCursor();
void updateHardwareCursor();

#endif
