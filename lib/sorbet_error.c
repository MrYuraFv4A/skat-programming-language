#include <stdio.h>

#include "skat.h"

char* SorbetErrorCodeToString(int code) {
    switch (code) {
        case ERR_MAIN_INVARGC:
            return "Invalid number of arguments";
        case ERR_SRC_FAILEDFOPEN_FR:
            return "Failed to open source file for reading";
        case ERR_SRC_MEMORY_ALLOCATION:
            return "Memory allocation error";
        case ERR_SRC_FREAD:
            return "Failed to read source file";
        case ERR_DYNAMICARRAY_MEMORY_ALLOCION:
            return "DynamicArray memory allocation error";
        case ERR_DYNAMICARRAY_INVCAP:
            return "DynamicArray invalid capacity";
        case ERR_DYNAMICARRAY_INVPTR:
            return "DynamicArray invalid pointer";
        case ERR_DYNAMICARRAY_CAPOVERFLOW:
            return "DynamicArray capacity overflow";
        case ERR_DYNAMICARRAY_INVELEMSIZE:
            return "DynamicArray invalid element size";
        case ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED:
            return "Syntax error: multiline comment not closed";
        case ERR_LEXER_UNKNOWN_OP:
            return "Syntax error: unknown operator";
        default:
            return "Undefined error code";
    }
}

SorbetError MakeError(int code, size_t pos, size_t len, unsigned int line, SourceFile *file) {
    
    SorbetError err = {0};
    err.code    = code;
    err.msg     = SorbetErrorCodeToString(code);
    err.line    = line;
    err.pos     = pos;
    err.len     = len;
    err.file    = file;

    return err;
}

void PrintSorbetError(SorbetError err) {

    fprintf(stderr, "%s\n", err.msg);
    fprintf(stderr, "In file %s on line: %u, Position: %zu, Length: %zu\n", err.file->path, err.line, err.pos, err.len);
    
    fprintf(stderr, "%s\n", err.file->data);
    for (size_t i = 0; i < err.pos; ++i)
        fprintf(stderr, " ");
    fprintf(stderr, "^");
    for (size_t i = 0; i < err.len; ++i)
        fprintf(stderr, "~");
}

int GetError(DynamicArray *p_arr, SorbetError *p_err, size_t index) {

    /* wip */

    int status = DybnamicArrayArrNullCheck(p_arr);
    if (status)
        return status;

    if (p_err == NULL) {
        SorbetError err = MakeError(ERR_DYNAMICARRAY_INVPTR, 0, 0, 0, NULL);
        PrintSorbetError(err);
        return ERR_DYNAMICARRAY_INVPTR;
    }

    return status;
}