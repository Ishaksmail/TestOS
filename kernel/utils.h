#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

int strlen(const char *str);
void itoa(int value, char *str, int base);
static inline unsigned char inb(unsigned short port);

#endif
