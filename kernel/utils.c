#include "utils.h"

int strlen(const char *str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

// تحويل رقم إلى نص (base 10 أو 16)
void itoa(int value, char *str, int base) {
    char *ptr = str, *ptr1 = str, tmp_char;
    int tmp_value;

    if (value == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    while (value != 0) {
        tmp_value = value % base;
        *ptr++ = (tmp_value < 10) ? tmp_value + '0' : tmp_value - 10 + 'A';
        value /= base;
    }
    *ptr-- = '\0';

    // عكس النص
    while(ptr1 < ptr) {
        tmp_char = *ptr;
        *ptr-- = *ptr1;
        *ptr1++ = tmp_char;
    }
}