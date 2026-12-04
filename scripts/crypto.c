#include "crypto.h"
#include <stddef.h>
#include <string.h>

int derive_shift(const char *master) {
    if (!master) {
        return 0;
    }

    int sum = 0;
    for (size_t i = 0; master[i] != '\0'; i++) {
        sum += (unsigned char)master[i];
    }

    return sum % 26;
}

void caesar_encrypt(char *s, int shift) {
    if (!s) {
        return;
    }

    int span = 26;
    int norm_shift = ((shift % span) + span) % span;

    for (size_t i = 0; s[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)s[i];

        if (ch >= 'a' && ch <= 'z') {
            s[i] = (char)('a' + ((ch - 'a') + norm_shift) % 26);
        } else if (ch >= 'A' && ch <= 'Z') {
            s[i] = (char)('A' + ((ch - 'A') + norm_shift) % 26);
        }
    }
}