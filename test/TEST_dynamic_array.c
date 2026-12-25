#include <stdio.h>

#include "../skat.h"

#define TEST_DYNAMICARRAY_TESTLIM 20965

int TestDynamicArray(void);

int main(void) {
    
    int status = TestDynamicArray();

    return status;
}

int TestDynamicArray(void) {

    Token token = {0};
    DynamicArray arr = {0};
    int status = DynamicArrayConstruct(&arr, sizeof(Token));
    if (status)
        return status;
    
    int statusAppend = CODE_OK;
    bool ok = true;
    for (int i = 0; i < TEST_DYNAMICARRAY_TESTLIM && ok; i++) {
        token.pos = i;
        statusAppend = Append(&arr, &token);
        if (statusAppend != CODE_OK) {
            fprintf(stderr, "Something went wrong\n");
            ok = false;
        }
    }

    if (statusAppend) {
        DynamicArrayDeconstruct(&arr);
        return statusAppend;
    }

    if (arr.size != TEST_DYNAMICARRAY_TESTLIM) {
        DynamicArrayDeconstruct(&arr);
        return -1;
    }

    fprintf(stdout, "DynamicArray capacity = %zu\n", arr.capacity);

    for (size_t i = 0; i < arr.size && status == CODE_OK; i++) {
        status = GetToken(&arr, &token, i);
        if (token.pos != i)
            status = -2;
    }

    if (status) {
        DynamicArrayDeconstruct(&arr);
        return status;
    }

    status = DynamicArrayDeconstruct(&arr);
    if (status) {
        DynamicArrayDeconstruct(&arr);
        return status;
    }

    DynamicArrayDeconstruct(&arr);
    return ok ? CODE_OK : statusAppend;
}