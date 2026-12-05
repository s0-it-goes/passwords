#include "../headers/passgen.h"
#include <string.h>
#include <stdlib.h>

static const char letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const char symbols[] = "!@#$%^&?><*()-+=";
static const char numbers[] = "1234567890";

static void fill(char *out, const char *symbols, int out_length) // static "приватит" функцию, ее не видно за пределами файла 
{
    // заполняет цифрами/символами массив
    int count = 1 + rand() % (out_length / 4);
    
        for(int i = 0; i < count; i++)
        {
            int rand_pos = rand() % out_length;
            int rand_symbol_pos = rand() % strlen(symbols);

            if (out[rand_pos] != '\0')
            {
                i--;
                continue;
            }

            out[rand_pos] = symbols[rand_symbol_pos];
        }
}

static bool has(const char *pwd, const char *compared) // вспомогательная функция для проверки надежности пароля
{
    // проверяет, есть ли цифры/спец.символы в пароле
    for(int i = 0; i < strlen(pwd); i++)
    {
        bool flag = false;

        for(int j = 0; j < strlen(compared); j++)
        {
            if (pwd[i] == compared[j])
            {
                return true; // если в pwd есть символ из compared
            }
        }

    }

    return false;
}

void generate_password(char *out, int length, int use_digits, int use_symbols)
{
    // генерирует случайны пароль
    if (length < 8)
        length = 8; // минимальная длина пароля 8 символов

    for(int i = 0; i < length; i++)
    {
        out[i] = '\0';
    }

    out[length] = '\0'; // конец пароля

    if (use_digits)
        fill(out, numbers, length);

    if (use_symbols)
        fill(out, symbols, length);

    for(int i = 0; i < length; i++)
    {
        int rand_letter_pos = rand() % strlen(letters);

        if (out[i] != '\0')
            continue;

        out[i] = letters[rand_letter_pos];
    }
}

int password_strength(const char *pwd)
{
    // проверяет силу пароля
    int strength = 0;

    int len = strlen(pwd);

    if (len < 8)
    {
        strength += len * 3;
        return strength;
    }
    

    if (has(pwd, numbers))
        strength += 20;

    if (has(pwd, symbols))
        strength += 20;
    
    if (has(pwd, letters))
        strength += 20;

    if (len <= 50)
        strength += 16 + (len - 8) * 24 / 42;
    else
        strength += 40;

    return strength;
}