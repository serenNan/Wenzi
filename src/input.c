/**
 * input.c - 输入处理模块实现
 */

#include <stdio.h>
#include <conio.h>
#include <string.h>
#include "input.h"

char input_get_char(void) {
    return (char)_getch();
}

int input_get_sequence(char *buffer, int max_len) {
    if (fgets(buffer, max_len, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    // 移除换行符
    int len = (int)strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    }

    return len;
}

int input_is_valid_move(char c) {
    c = input_to_upper(c);
    return (c == 'W' || c == 'A' || c == 'S' || c == 'D' || c == 'I');
}

int input_is_valid_control(char c) {
    c = input_to_upper(c);
    return (c == 'W' || c == 'A' || c == 'S' || c == 'D' ||
            c == 'I' || c == 'Q' || c == 'Z' || c == 'Y');
}

char input_to_direction(char c) {
    c = input_to_upper(c);
    switch (c) {
        case 'W': return DIR_UP;
        case 'S': return DIR_DOWN;
        case 'A': return DIR_LEFT;
        case 'D': return DIR_RIGHT;
        case 'I': return DIR_STAY;
        default:  return 0;
    }
}

char input_to_upper(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c;
}
