#include <errno.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>

#include "msgs.h"
#include "skat.h"

int main(int argc, char *argv[]) {
        setlocale(LC_ALL, "ru_RU.UTF-8");
        printf("Начало работы\n");

        if (argc != 2) {
                printf("%s\n", MSG_MAIN_INVARGC);
                return ERR_MAIN_INVARGC;
        }

        int status = CODE_OK;

        SourceFile *p_src;
        if ((status = SourceFileConstruct(&p_src, argv[1])))
                goto cleanup;

        DynamicArray tokens = {0};
        if ((status = DynamicArrayConstruct(&tokens, sizeof(Token))))
                goto cleanup;

        DynamicArray sorbetErrors = {0};
        if ((status = DynamicArrayConstruct(&sorbetErrors, sizeof(SorbetError))))
                goto cleanup;

        if ((status = SliceToTokens(p_src, &tokens, &sorbetErrors))) {
                SorbetListError(&sorbetErrors);
                status = CODE_ERR;
                goto cleanup;
        }

        ListTokens(&tokens, p_src->data);

cleanup:
        StatusPrint(status);
        StatusPrint(SourceFileFree(p_src));
        StatusPrint(DynamicArrayDeconstruct(&tokens));
        StatusPrint(DynamicArrayDeconstruct(&sorbetErrors));

        return CODE_OK;
}