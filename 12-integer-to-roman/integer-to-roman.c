#include <stdlib.h>
#include <string.h>

char* intToRoman(int num) {
    static const int values[] = {
        1000, 900, 500, 400,
        100,  90,  50,  40,
        10,   9,   5,   4,
        1
    };
    static const char* const symbols[] = {
        "M",  "CM", "D",  "CD",
        "C",  "XC", "L",  "XL",
        "X",  "IX", "V",  "IV",
        "I"
    };
    const int count = (int)(sizeof(values) / sizeof(values[0]));

    char* result = (char*)malloc(20);
    if (result == NULL) {
        return NULL;
    }

    int pos = 0;
    for (int i = 0; i < count && num > 0; i++) {
        while (num >= values[i]) {
            size_t symLen = strlen(symbols[i]);
            memcpy(result + pos, symbols[i], symLen);
            pos += (int)symLen;
            num -= values[i];
        }
    }

    result[pos] = '\0';
    return result;
}