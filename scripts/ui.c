#include "../headers/ui.h"
#include "../headers/passgen.h"
#include <stdio.h>
#include <string.h>

#define BAR_WIDTH 15

static void print_bar(int score)
{
    // функция, которая рисует шкалу надёжности ██████████████░░░░░░ типа такой
    int filled = score * BAR_WIDTH / 100;

    for(int i = 0; i < BAR_WIDTH; i++)
    {
        if (i < filled)
            printf("■");
        else
            printf("□");
    }
}

static char *hide_password()
{
    return "********";
}

void print_table(const Entry *arr, int n)
{
    printf("%-21s %-20s %-21s %-25s\n", "сервис", "логин", "пароль", "надёжность"); // т.к. кириллица кодируется 2-мя байтами, нужно учитывать и добавить лишние байты для отступов
    
    for(int i = 0; i < n; i++)
    {
        int score = password_strength(arr[i].password);
        printf("%-15s %-15s %-15s %-5d", arr[i].service, arr[i].login, hide_password(), score);
        print_bar(score);
        printf("\n");
    }
}

int find_by_service(const Entry *arr, int n, const char *name)
{
    for(int i = 0; i < n; i++)
    {
        if(strcmp(arr[i].service, name) == 0)
            return i; // индекс найденного сервиса
    }

    return -1;  // если не найден, возвращается -1
}