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

    int status = CODE_OK;

    SourceFile src = {0};
    if ((status = SourceFileLoad(&src, argv[1])))
        goto cleanup;
    
    DynamicArray tokens = {0};
    if ((status = DynamicArrayConstruct(&tokens, sizeof(Token))))
        goto cleanup;

    if ((status = SliceToTokens(src, &tokens)))
        goto cleanup;
    

cleanup:
    int statusSourceFileFree = SourceFileFree(&src);
    if (statusSourceFileFree) fprintf(stderr, "DynamicArray deconstruction failed with code %d\n", statusSourceFileFree);

    int statusDynamicArrayDeconstruct = DynamicArrayDeconstruct(&tokens);
    if (statusDynamicArrayDeconstruct) fprintf(stderr, "DynamicArray deconstruction failed with code %d\n", statusDynamicArrayDeconstruct);
    
    return status;
}