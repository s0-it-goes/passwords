#include "../headers/vault.h"
#include "../headers/crypto.h"
#include <stdio.h>
#include <string.h>

#define VAULT_FILE "vault.txt"
#define CHECK_WORD "VAULT_OK"
#define LINE_LEN   (FIELD_LEN * 3 + 8)

static void encrypt_field(const char *in, const char *master, char *out)
{
    strcpy(out, in);                            // out: минимум FIELD_LEN байт
    caesar_encrypt(out, derive_shift(master));
    xor_crypt(out, master);
}

static int decrypt_field(const char *in, const char *master, char *out)
{
    if (strlen(in) >= FIELD_LEN)
        return -1;
    strcpy(out, in);
    xor_crypt(out, master);
    caesar_decrypt(out, derive_shift(master));
    return 0;
}

int vault_field_ok(const char *s)
{
    size_t len = strlen(s);
    if (len == 0 || len >= FIELD_LEN)
        return 0;
    return strpbrk(s, ";\r\n") == NULL;
}

int vault_exists(void)
{
    FILE *f = fopen(VAULT_FILE, "r");
    if (f == NULL)
        return 0;
    fclose(f);
    return 1;
}

int vault_load(const char *master, Entry *arr, int max)
{
    FILE *f = fopen(VAULT_FILE, "r");
    if (f == NULL)
        return -1;

    char line[LINE_LEN];

    // 1-я строка: контрольное слово
    if (fgets(line, sizeof(line), f) == NULL)
    {
        fclose(f);
        return -1;
    }
    line[strcspn(line, "\r\n")] = '\0';

    char check[FIELD_LEN];
    if (decrypt_field(line, master, check) != 0 || strcmp(check, CHECK_WORD) != 0)
    {
        fclose(f);
        return -2;                              // неверный мастер-пароль
    }

    int count = 0;
    while (count < max && fgets(line, sizeof(line), f) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
            continue;

        char *p1 = strchr(line, ';');
        char *p2 = p1 ? strchr(p1 + 1, ';') : NULL;
        if (p1 == NULL || p2 == NULL)
        {
            fclose(f);
            return -1;                          // битая строка
        }
        *p1 = '\0';
        *p2 = '\0';

        if (decrypt_field(line,   master, arr[count].service)  != 0 ||
            decrypt_field(p1 + 1, master, arr[count].login)    != 0 ||
            decrypt_field(p2 + 1, master, arr[count].password) != 0)
        {
            fclose(f);
            return -1;
        }
        count++;
    }

    fclose(f);
    return count;
}

int vault_save(const char *master, const Entry *arr, int n)
{
    FILE *f = fopen(VAULT_FILE, "w");
    if (f == NULL)
        return -1;

    char a[FIELD_LEN], b[FIELD_LEN], c[FIELD_LEN];

    encrypt_field(CHECK_WORD, master, a);
    fprintf(f, "%s\n", a);

    for (int i = 0; i < n; i++)
    {
        encrypt_field(arr[i].service,  master, a);
        encrypt_field(arr[i].login,    master, b);
        encrypt_field(arr[i].password, master, c);
        fprintf(f, "%s;%s;%s\n", a, b, c);
    }

    return fclose(f) == 0 ? 0 : -1;
}