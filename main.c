#include <stdio.h>
#include <locale.h>
#include "skat.h"

int main(int argc, char argv[]) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    printf("Начало работы\n");

    TestTokenArray();

    return 0;
}