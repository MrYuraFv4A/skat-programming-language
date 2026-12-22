#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <locale.h>

#include "skat.h"
#include "msgs.h"

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    printf("Начало работы\n");

    if (argc != 2) {
        printf("%s\n", MSG_MAIN_INVARGC);
        return ERR_MAIN_INVARGC;
    }

    FILE *fr = fopen(argv[1], "r");
    if (fr == NULL) {
        fprintf(stderr, "Failed opening the source-code file \"%s\": %s\n", argv[1], strerror(errno));
        return ERR_MAIN_FAILEDFOPEN_FR;
    }
    
    DynamicArray tokens = {0};
    int signal = DynamicArrayConstruct(&tokens, sizeof(Token));
    if (signal) {
        fclose(fr);
        return signal;
    }

    signal = SliceToTokens(fr, &tokens);
    if (signal) goto cleanup;
    

cleanup:
    fclose(fr);
    signal = DynamicArrayDeconstruct(&tokens);
    return signal;
}