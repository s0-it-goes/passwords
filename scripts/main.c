#include "../headers/ui.h"
#include "../headers/vault.h"
#include "../headers/passgen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

#define MIN_MASTER_LEN 8

/* ---------- ввод ---------- */

static void read_line(const char *prompt, char *out, size_t size)
{
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(out, (int)size, stdin) == NULL)
    {
        out[0] = '\0';
        return;
    }

    size_t len = strlen(out);
    if (len > 0 && out[len - 1] == '\n')
        out[len - 1] = '\0';
    else
    {
        int c; // не влезло: выбросить остаток строки
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

static void read_hidden(const char *prompt, char *out, size_t size)
{
    /*
    печатает приглашение, читает строку через fgets (не больше size - 1 символов), 
    убирает '\n' в конце, а если ввод не влез, выбрасывает остаток из stdin. 
    При конце ввода (Ctrl+D) кладёт в out пустую строку.
    */
   
    struct termios old, hidden;

    if (tcgetattr(STDIN_FILENO, &old) != 0)  // не терминал: читаем как обычно
    // сохраняет текущие настройки терминала в old. 
    // Если вызов вернул ошибку, ввод идёт не с терминала (пайп или файл), и функция просто вызывает read_line.
    {
        read_line(prompt, out, size);
        return;
    }

    hidden = old;
    hidden.c_lflag &= ~ECHO; // копирует настройки и сбрасывает флаг эха
    tcsetattr(STDIN_FILENO, TCSANOW, &hidden); // применяет настройки: символы перестают отображаться

    read_line(prompt, out, size); // читает пароль как обычную строку 

    tcsetattr(STDIN_FILENO, TCSANOW, &old); // возвращает эхо обратно
    printf("\n"); // переводит строку: Enter при выключенном эхе курсор вниз не двигает.
}

static int ask_yes(const char *prompt)
{
    char buf[8];
    read_line(prompt, buf, sizeof(buf));
    return buf[0] == 'y' || buf[0] == 'Y';
}

/* ---------- меню ---------- */

static void print_menu(void)
{
    printf("\n1. Показать записи\n");
    printf("2. Добавить запись\n");
    printf("3. Найти сервис (показать пароль)\n");
    printf("0. Выйти\n");
}

static int read_choice(void)
{
    char buf[16];
    read_line("> ", buf, sizeof(buf));
    return atoi(buf);
}

/* ---------- действия ---------- */

static int create_vault(char *master, size_t size)
{
    char again[FIELD_LEN];

    printf("Хранилище не найдено, создаём новое.\n");
    for (;;)
    {
        read_hidden("Придумайте мастер-пароль: ", master, size);
        read_hidden("Повторите: ", again, sizeof(again));

        if (strlen(master) < MIN_MASTER_LEN)
            printf("Минимум %d символов.\n", MIN_MASTER_LEN);
        else if (!vault_field_ok(master))
            printf("Недопустимые символы (; или перевод строки).\n");
        else if (strcmp(master, again) != 0)
            printf("Пароли не совпадают.\n");
        else
            break;
    }

    printf("Надёжность мастер-пароля: %d/100\n", password_strength(master));
    return vault_save(master, NULL, 0);
}

static void add_entry(Entry *arr, int *count, const char *master)
{
    if (*count >= MAX_ENTRIES)
    {
        printf("Хранилище заполнено.\n");
        return;
    }

    Entry e = {0};
    read_line("Сервис: ", e.service, sizeof(e.service));
    read_line("Логин: ",  e.login,   sizeof(e.login));

    if (ask_yes("Сгенерировать пароль? (y/n): "))
    {
        char buf[16];
        read_line("Длина (8..63): ", buf, sizeof(buf));
        int len = atoi(buf);
        if (len < 8) len = 8;
        if (len > FIELD_LEN - 1) len = FIELD_LEN - 1;

        int digits  = ask_yes("Цифры? (y/n): ");
        int symbols = ask_yes("Спецсимволы? (y/n): ");

        generate_password(e.password, len, digits, symbols);
        printf("Пароль: %s\n", e.password);
    }
    else
    {
        read_hidden("Пароль: ", e.password, sizeof(e.password));
    }

    if (!vault_field_ok(e.service) || !vault_field_ok(e.login) || !vault_field_ok(e.password))
    {
        printf("Поле пустое, длиннее 63 символов или содержит ';'. Запись не добавлена.\n");
        return;
    }

    arr[(*count)++] = e;
    printf("Надёжность пароля: %d/100\n", password_strength(e.password));

    if (vault_save(master, arr, *count) != 0)
        printf("Не удалось сохранить vault.txt\n");
}

static void find_entry(const Entry *arr, int count)
{
    char name[FIELD_LEN];
    read_line("Сервис: ", name, sizeof(name));

    int idx = find_by_service(arr, count, name);
    if (idx < 0)
        printf("Не найдено.\n");
    else
        printf("%s / %s / %s\n", arr[idx].service, arr[idx].login, arr[idx].password);
}

/* ---------- main ---------- */

int main(void)
{
    srand((unsigned)time(NULL));

    char master[FIELD_LEN];
    Entry arr[MAX_ENTRIES];
    int count = 0;

    if (!vault_exists())
    {
        if (create_vault(master, sizeof(master)) != 0)
        {
            printf("Не удалось создать vault.txt\n");
            return 1;
        }
    }
    else
    {
        read_hidden("Мастер-пароль: ", master, sizeof(master));
        count = vault_load(master, arr, MAX_ENTRIES);

        if (count == -2) { printf("Неверный мастер-пароль.\n"); return 1; }
        if (count < 0)   { printf("Ошибка чтения vault.txt.\n"); return 1; }
        printf("Загружено записей: %d\n", count);
    }

    int choice;
    do
    {
        print_menu();
        choice = read_choice();

        switch (choice)
        {
            case 1: print_table(arr, count);        break;
            case 2: add_entry(arr, &count, master); break;
            case 3: find_entry(arr, count);         break;
            case 0:                                 break;
            default: printf("Нет такого пункта.\n");
        }
    } while (choice != 0);

    if (vault_save(master, arr, count) != 0)
        printf("Не удалось сохранить vault.txt\n");

    memset(master, 0, sizeof(master));
    return 0;
}