#ifndef VAULT_H
#define VAULT_H

#define FIELD_LEN   64
#define MAX_ENTRIES 100

typedef struct
{
    char service[FIELD_LEN];
    char login[FIELD_LEN];
    char password[FIELD_LEN];
} Entry;

// число записей (>= 0), -1 ошибка файла, -2 неверный мастер-пароль
int vault_load(const char *master, Entry *arr, int max);

// 0 при успехе, -1 при ошибке
int vault_save(const char *master, const Entry *arr, int n);

// 1 если vault.txt существует, иначе 0
int vault_exists(void);

// 1 если строку можно хранить (непустая, влезает в поле, нет ';' '\n' '\r'), иначе 0
int vault_field_ok(const char *s);

#endif