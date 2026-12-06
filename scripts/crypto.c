#include "../headers/crypto.h"
#include <string.h>

int derive_shift(const char *master)
{
    if (master == NULL)
        return 0;

    int sum = 0;
    for (size_t i = 0; master[i] != '\0'; i++)
        sum += (unsigned char)master[i];

    return sum % 26;
}

void caesar_encrypt(char *s, int shift)
{
    if (s == NULL)
        return;

    int norm_shift = ((shift % 26) + 26) % 26;

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)s[i];

        if (ch >= 'a' && ch <= 'z')
            s[i] = (char)('a' + ((ch - 'a') + norm_shift) % 26);
        else if (ch >= 'A' && ch <= 'Z')
            s[i] = (char)('A' + ((ch - 'A') + norm_shift) % 26);
    }
}

void caesar_decrypt(char *s, int shift)
{
    int norm_shift = ((shift % 26) + 26) % 26;
    caesar_encrypt(s, 26 - norm_shift);
}

// байты, которых не должно быть в файле: конец строки, переводы строк, разделитель
static int is_forbidden(unsigned char c)
{
    return c == '\0' || c == '\n' || c == '\r' || c == ';';
}

void xor_crypt(char *s, const char *key)
{
    if (s == NULL || key == NULL)
        return;

    size_t key_len = strlen(key);
    if (key_len == 0)
        return;

    size_t len = strlen(s);                  // длина считается один раз, до изменений
    for (size_t i = 0; i < len; i++)
    {
        unsigned char r = (unsigned char)s[i] ^ (unsigned char)key[i % key_len];
        if (!is_forbidden(r))                // опасный результат: байт оставляем как есть
            s[i] = (char)r;
    }
}