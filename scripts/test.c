#include "../headers/vault.h"
#include "../headers/crypto.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    // 1. шифрование туда-обратно на нескольких ключах
    const char *keys[] = { "master123", "a", "Zz!9", "очень длинный мастер-пароль 12345" };
    for (int k = 0; k < 4; k++)
    {
        char s[] = "GitHub_user42!@#";
        char orig[sizeof(s)];
        strcpy(orig, s);

        caesar_encrypt(s, derive_shift(keys[k]));
        xor_crypt(s, keys[k]);
        xor_crypt(s, keys[k]);
        caesar_decrypt(s, derive_shift(keys[k]));
        printf("ключ %d: %s\n", k, strcmp(s, orig) == 0 ? "OK" : "ОШИБКА");
    }

    // 2. файл
    Entry a[2] = { {"github", "soitgoes", "qwerty123"}, {"vk", "ivan", "pass!"} };
    printf("save: %d\n", vault_save("master123", a, 2));

    Entry b[MAX_ENTRIES];
    int n = vault_load("master123", b, MAX_ENTRIES);
    printf("load: %d\n", n);
    for (int i = 0; i < n; i++)
        printf("  %s / %s / %s\n", b[i].service, b[i].login, b[i].password);

    printf("неверный пароль: %d (ожидается -2)\n", vault_load("wrong", b, MAX_ENTRIES));
    return 0;
}