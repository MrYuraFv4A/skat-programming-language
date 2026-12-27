#include <stdint.h>
#include <stdio.h>

#include "../skat.h"

char *SorbetErrorCodeToString(int code) {
        switch (code) {
        case ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED:
                return "Syntax error: multiline comment is not closed";
        case ERR_LEXER_UNKNOWN_OP:
                return "Syntax error: unknown operator";
        case ERR_LEXER_TOOMANYDOTS:
                return "Syntax error: too many dots in float number";
        case ERR_LEXER_STRING_NOT_CLOSED:
                return "Syntax error: string is not closed";
        default:
                return "Undefined sorbet-error code";
        }
}

SorbetError MakeError(int code, size_t pos, size_t len, unsigned int line, SourceFile *file) {

        SorbetError err = {0};
        err.code = code;
        err.msg = SorbetErrorCodeToString(code);
        err.line = line;
        err.pos = pos;
        err.len = len;
        err.file = file;

        return err;
}

void PrintSorbetError(SorbetError err) {
        fprintf(stderr, "%s\n", err.msg);
        fprintf(stderr, "In file %s:%u:%zu\n%6u | ", err.file->path,
                err.line, err.pos, err.line);

        size_t line_start = err.pos;
        if (line_start > 0 && err.file->data[line_start] == '\n') {
                line_start--;
        }

        while (line_start > 0 && err.file->data[line_start - 1] != '\n') {
                line_start--;
        }

        for (size_t i = line_start; err.file->data[i] != '\0' && err.file->data[i] != '\n'; i++) {
                fputc(err.file->data[i], stderr);
        }

        fprintf(stderr, "\n%8c ", '|');

        for (size_t i = line_start; i < err.pos; ++i) {
                fputc(err.file->data[i] == '\t' ? '\t' : ' ', stderr);
        }

        fprintf(stderr, "^");
        for (size_t i = 1; i < err.len &&
                           !(err.file->data[err.pos + i] == '\0' ||
                             err.file->data[err.pos + i] == '\n');
             i++) {
                fprintf(stderr, "~");
        }

        fprintf(stderr, "\n");
}

int GetError(DynamicArray *p_arr, SorbetError *p_err, size_t index) {

        int status = DynamicArrayArrNullCheck(p_arr);
        if (status)
                return status;

        if (p_err == NULL)
                return ERR_DYNAMICARRAY_INVPTR;

        if (index >= p_arr->size)
                return ERR_DYNAMICARRAY_OUTOFBOUNDS;

        *p_err = ((SorbetError *)p_arr->value)[index];

        return CODE_OK;
}

int SorbetListError(DynamicArray *p_arr) {

        int status = DynamicArrayArrNullCheck(p_arr);
        if (status)
                return status;

        for (size_t i = 0; i < p_arr->size && status == CODE_OK; i++) {
                SorbetError err = {0};
                if ((status = GetError(p_arr, &err, i)))
                        continue;

                fprintf(stderr, "Error %zu:\n", i + 1);
                PrintSorbetError(err);
                fprintf(stderr, "\n");
        }

        return status;
}