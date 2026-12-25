#include <stdio.h>

#include "../skat.h"

int StatusPrint(int code) {

    switch (code) {
        case CODE_OK:
            break;
        case CODE_ERR:
            fprintf(stderr, "Status: Error\n");
            break;
        case ERR_MAIN_INVARGC:
            fprintf(stderr, "Main: Invalid number of arguments\n");
            break;
        case ERR_SRC_FAILEDFOPEN_FR:
            fprintf(stderr, "SourceFile: Failed to open source file for reading\n");
            break;
        case ERR_SRC_MEMORY_ALLOCATION:
            fprintf(stderr, "SourceFile: Memory allocation error\n");
            break;
        case ERR_SRC_FREAD:
            fprintf(stderr, "SourceFile: Failed to read source file\n");
            break;
        case ERR_DYNAMICARRAY_MEMORY_ALLOCION:
            fprintf(stderr, "DynamicArray: Memory allocation error\n");
            break;
        case ERR_DYNAMICARRAY_INVCAP:
            fprintf(stderr, "DynamicArray: Invalid capacity\n");
            break;
        case ERR_DYNAMICARRAY_INVPTR:
            fprintf(stderr, "DynamicArray: Invalid pointer\n");
            break;
        case ERR_DYNAMICARRAY_CAPOVERFLOW:
            fprintf(stderr, "DynamicArray: Capacity overflow\n");
            break;
        case ERR_DYNAMICARRAY_INVELEMSIZE:
            fprintf(stderr, "DynamicArray: Invalid element size\n");
            break;
        case ERR_DYNAMICARRAY_OUTOFBOUNDS:
            fprintf(stderr, "DynamicArray: Index out of bounds\n");
            break;
        default:
            fprintf(stderr, "Status: Unknown error code\n");
            return ERR_STATUS_UNKNOWN;
    }

    return code;
}