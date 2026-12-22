#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "skat.h"
#include "msgs.h"

#define DYNAMICARRAY_INIT_CAP 1024

#define DYNAMICARRAY_ARR_NULLCHECK if (p_arr == NULL) { fprintf(stderr, "Invalid pointer: %s\n", MSG_DYNAMICARRAY_INVPTR); return ERR_DYNAMICARRAY_INVPTR; }
#define DYNAMICARRAY_EL_NULLCHECK if (el == NULL) { fprintf(stderr, "NULL ptr on el: %s\n", MSG_DYNAMICARRAY_INVPTR); return ERR_DYNAMICARRAY_INVPTR; }
#define DYNAMICARRAY_CAPCHECK if (p_arr->capacity == 0) { fprintf(stderr, "Invalid capacity: %s\n", MSG_DYNAMICARRAY_INVCAP); return ERR_DYNAMICARRAY_INVCAP; }
#define DYNAMICARRAY_ELEMSIZECHECK if (p_arr->elemSize < 1) { fprintf(stderr, "Invalid elemSize: %s\n", MSG_DYNAMICARRAY_INVELEMSIZE); return ERR_DYNAMICARRAY_INVELEMSIZE; }

int Append(DynamicArray *p_arr, void *el) {

    DYNAMICARRAY_ARR_NULLCHECK

    DYNAMICARRAY_EL_NULLCHECK

    DYNAMICARRAY_CAPCHECK

    DYNAMICARRAY_ELEMSIZECHECK

    if (p_arr->size == p_arr->capacity) {
        char *dest;
        if (p_arr->capacity > SIZE_MAX / p_arr->elemSize / 2) {
            fprintf(stderr, "Memory allocation error: %s\n", MSG_DYNAMICARRAY_CAPOVERFLOW);
            return ERR_DYNAMICARRAY_CAPOVERFLOW;
        }
        
        dest = malloc(p_arr->elemSize * p_arr->capacity * 2);
        
        if (dest == NULL) {
            fprintf(stderr, "Memory allocation error: %s\n", MSG_DYNAMICARRAY_MEMORY_ALLOCION);
            return ERR_DYNAMICARRAY_MEMORY_ALLOCION;
        }

        p_arr->capacity *= 2;
        memcpy(dest, p_arr->value, p_arr->elemSize * (p_arr->size));
        free(p_arr->value);
        p_arr->value = dest;
    }

    memcpy((char *)p_arr->value + p_arr->elemSize * p_arr->size, el, p_arr->elemSize);
    p_arr->size++;

    return CODE_OK;
}

int DynamicArrayConstruct(DynamicArray *p_arr, size_t elemSize) {
    
    DYNAMICARRAY_ARR_NULLCHECK

    if (elemSize < 1) {
        fprintf(stderr, "Invalid elemSize: %s\n", MSG_DYNAMICARRAY_INVELEMSIZE);
        return ERR_DYNAMICARRAY_INVELEMSIZE;
    }

    if (elemSize > SIZE_MAX / DYNAMICARRAY_INIT_CAP) {
        fprintf(stderr, "Memory allocation error: %s\n", MSG_DYNAMICARRAY_CAPOVERFLOW);
        return ERR_DYNAMICARRAY_CAPOVERFLOW;
    }

    p_arr->capacity = 0;
    p_arr->size = 0;
    p_arr->elemSize = elemSize;
    p_arr->value = malloc(p_arr->elemSize * DYNAMICARRAY_INIT_CAP);

    if (p_arr->value == NULL) {
        fprintf(stderr, "Memory allocation error: %s\n", MSG_DYNAMICARRAY_MEMORY_ALLOCION);
        return ERR_DYNAMICARRAY_MEMORY_ALLOCION;
    }

    p_arr->capacity = DYNAMICARRAY_INIT_CAP;
    
    return CODE_OK;
}

int DynamicArrayDeconstruct(DynamicArray *p_arr) {

    DYNAMICARRAY_ARR_NULLCHECK

    free(p_arr->value);
    p_arr->value = NULL;
    p_arr->elemSize = 0;
    p_arr->capacity = 0;
    p_arr->size = 0;

    return CODE_OK;
}

int TestDynamicArray(void) {

    Token token = {0};
    DynamicArray arr = {0};
    int signal = DynamicArrayConstruct(&arr, sizeof(Token));
    if (signal)
        return signal;
    
    int signalAppend = CODE_OK;
    bool ok = true;
    for (int i = 0; i < 20965 && ok; i++) {
        token.pos = i;
        signalAppend = Append(&arr, &token);
        if (signalAppend != CODE_OK) {
            fprintf(stderr, "Something went wrong\n");
            ok = false;
        }
    }

    if (signalAppend) {
        DynamicArrayDeconstruct(&arr);
        return signalAppend;
    }

    if (arr.size != 20965) {
        DynamicArrayDeconstruct(&arr);
        return -1;
    }

    fprintf(stdout, "DynamicArray capacity = %zu\n", arr.capacity);

    for (size_t i = 0; i < arr.size && signal == CODE_OK; i++) {
        signal = GetToken(&arr, &token, i);
        if (token.pos != i)
            signal = -2;
    }

    if (signal) {
        DynamicArrayDeconstruct(&arr);
        return signal;
    }

    signal = DynamicArrayDeconstruct(&arr);
    if (signal) {
        DynamicArrayDeconstruct(&arr);
        return signal;
    }

    DynamicArrayDeconstruct(&arr);
    return ok ? CODE_OK : signalAppend;
}
