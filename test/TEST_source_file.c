#include <stdio.h>
#include <locale.h>

#include "../skat.h"

int SourceFileTest(char *path);

int main(int argc, char *argv[]) {

    if (argc != 2)
        return ERR_MAIN_INVARGC;

    setlocale(LC_ALL, "ru_RU.UTF-8");
    int status = SourceFileTest(argv[1]);

    return status;
}

int SourceFileTest(char *path) {

    SourceFile src = {0};
    int status = SourceFileLoad(&src, path);
    if (status)
        return status;
    
    printf("%40s\n%s\n", path, src.data);

    return status;
}