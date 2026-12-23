#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "../skat.h"
#include "../msgs.h"

#define DYNAMICARRAY_INIT_CAP 1024

/* error handling */

int DynamicArrayArrNullCheck(DynamicArray *p_arr) {
    if (p_arr == NULL) {
        fprintf(stderr, "Invalid pointer: %s\n", MSG_DYNAMICARRAY_INVPTR);
        return ERR_DYNAMICARRAY_INVPTR;
    }
    return CODE_OK;
}

int DynamicArrayElNullCheck(void *el) {
    if (el == NULL) {
        fprintf(stderr, "NULL ptr on el: %s\n", MSG_DYNAMICARRAY_INVPTR);
        return ERR_DYNAMICARRAY_INVPTR;
    }
    return CODE_OK;
}

int DynamicArrayCapCheck(DynamicArray *p_arr) {
    if (p_arr->capacity == 0) {
        fprintf(stderr, "Invalid capacity: %s\n", MSG_DYNAMICARRAY_INVCAP);
        return ERR_DYNAMICARRAY_INVCAP;
    }
    return CODE_OK;
}

int DynamicArrayElemSizeCheck(DynamicArray *p_arr) {
    if (p_arr->elemSize < 1) {
        fprintf(stderr, "Invalid elemSize: %s\n", MSG_DYNAMICARRAY_INVELEMSIZE);
        return ERR_DYNAMICARRAY_INVELEMSIZE;
    }
    return CODE_OK;
}

/* logic */

int Append(DynamicArray *p_arr, void *el) {

    int status;
    if ((status = DynamicArrayArrNullCheck(p_arr)))
        return status;

    if ((status = DynamicArrayElNullCheck(el)))
        return status;

    if ((status = DynamicArrayCapCheck(p_arr)))
        return status;

    if ((status = DynamicArrayElemSizeCheck(p_arr)))
        return status;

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
    
    int status = DynamicArrayArrNullCheck(p_arr);
    if (status)
        return status;

    if (elemSize < 1) {
        fprintf(stderr, "ElemSize to small: %s\n", MSG_DYNAMICARRAY_INVELEMSIZE);
        return ERR_DYNAMICARRAY_INVELEMSIZE;
    }

    if (elemSize > SIZE_MAX / DYNAMICARRAY_INIT_CAP) {
        fprintf(stderr, "ElemSize too big: %s\n", MSG_DYNAMICARRAY_INVELEMSIZE);
        return ERR_DYNAMICARRAY_INVELEMSIZE;
    }

    p_arr->capacity = 0;
    p_arr->size = 0;
    p_arr->elemSize = elemSize;
    p_arr->value = malloc(p_arr->elemSize * DYNAMICARRAY_INIT_CAP);

    if (p_arr->value == NULL) {
        fprintf(stderr, "Memory allocation error: %s\n", MSG_DYNAMICARRAY_INVPTR);
        return ERR_DYNAMICARRAY_INVPTR;
    }

    p_arr->capacity = DYNAMICARRAY_INIT_CAP;
    
    return CODE_OK;
}

int DynamicArrayDeconstruct(DynamicArray *p_arr) {

    int status = DynamicArrayArrNullCheck(p_arr);
    if (status)
        return status;

    free(p_arr->value);
    p_arr->value = NULL;
    p_arr->elemSize = 0;
    p_arr->capacity = 0;
    p_arr->size = 0;

    return CODE_OK;
}