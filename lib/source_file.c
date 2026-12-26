#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../skat.h"

int SourceFileLoad(SourceFile *p_src, const char *path) {

        FILE *fr = fopen(path, "rb");
        if (fr == NULL) {
                perror("fopen");
                fprintf(stderr, "Path: %s\n", path);
                return ERR_SRC_FAILEDFOPEN_FR;
        }

        int status = CODE_OK;
        if (fseek(fr, 0, SEEK_END) != 0) {
                perror("fseek");
                status = ERR_SRC_FAILEDFOPEN_FR;
                goto cleanup;
        }

        long size = ftell(fr);
        if (size < 0) {
                perror("ftell");
                status = ERR_SRC_FAILEDFOPEN_FR;
                goto cleanup;
        }

        rewind(fr);

        char *buff = malloc((size_t)size + 1);
        if (buff == NULL) {
                perror("malloc");
                status = ERR_SRC_MEMORY_ALLOCATION;
                goto cleanup;
        }

        size_t numBytesRead = fread(buff, 1, (size_t)size, fr);
        if (numBytesRead != (size_t)size) {
                free(buff);
                perror("fread");
                status = ERR_SRC_FREAD;
                goto cleanup;
        }

        buff[numBytesRead] = '\0';
        p_src->data = buff;
        p_src->len = (size_t)size + 1;
        p_src->path = strdup(path);

cleanup:
        fclose(fr);
        return status;
}

int SourceFileConstruct(SourceFile **p2_src, const char *path) {

        *p2_src = (SourceFile *)malloc(sizeof(SourceFile));
        if (*p2_src == NULL) {
                perror("malloc");
                return ERR_SRC_MEMORY_ALLOCATION;
        }

        int status = SourceFileLoad(*p2_src, path);
        if (status)
                return status;

        return CODE_OK;
}

int SourceFileFree(SourceFile *p_src) {

        free(p_src->data);
        free(p_src->path);

        p_src->data = NULL;
        p_src->len = 0;
        p_src->path = NULL;

        return CODE_OK;
}