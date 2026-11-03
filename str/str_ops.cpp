#include "str_ops.h"
#include <iostream>

std::size_t str_len(const char *s) {
    std::size_t len = 0;
    while (s && s[len] != '\0') {
        ++len;
    }
    return len;
}

void str_copy(char *dst, const char *src) {
    while (src && *src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
}

char *str_alloc(const char *src) {
    char *copy = new char[str_len(src) + 1];
    str_copy(copy, src);
    return copy;
}

void str_delete(char *&s) {
    delete[] s;
    s = nullptr;
}

void str_print(const char *s) {
    std::cout << (s ? s : "") << '\n';
}

void str_replace_char(char *s, char from, char to) {
    if (!s) {
        return;
    }
    for (; *s != '\0'; ++s) {
        if (*s == from) {
            *s = to;
        }
    }
}

std::size_t str_remove_char(char *s, char ch) {
    if (!s) {
        return 0;
    }

    char *read = s;
    char *write = s;
    for (; *read != '\0'; ++read) {
        if (*read != ch) {
            *write++ = *read;
        }
    }
    *write = '\0';
    return read - write;
}
