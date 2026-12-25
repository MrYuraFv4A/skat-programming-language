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
    
    DynamicArray sorbetErrors = {0};
    if ((status = DynamicArrayConstruct(&sorbetErrors, sizeof(SorbetError))))
        goto cleanup;

    if ((status = SliceToTokens(src, &tokens, &sorbetErrors))) {
        SorbetListError(&sorbetErrors);
        status = CODE_ERR;
        goto cleanup;
    }
    

cleanup:
    StatusPrint(status);
    StatusPrint(SourceFileFree(&src));
    StatusPrint(DynamicArrayDeconstruct(&tokens));
    StatusPrint(DynamicArrayDeconstruct(&sorbetErrors));

    return CODE_OK;
}