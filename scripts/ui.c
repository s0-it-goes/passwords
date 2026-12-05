#include "../headers/ui.h"
#include <stdio.h>
#include <string.h>

void print_table(const Entry *arr, int n)
{

}

int main()
{
    Entry pass = {"github", "soitgoes", "qwerty123"};

    printf("%s, %s, %s\n", pass.service, pass.login, pass.password);

    return 0;
}