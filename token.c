#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "skat.h"
#include "msgs.h"

#define TOKENARRAY_INIT_CAP 32

typedef enum {
    ONE,
} TokenType;

typedef struct {
    FILE *origin;
    unsigned int pos;
    unsigned int len;
    TokenType tokenType;
} Token;

typedef struct {
    Token *value;
    size_t capacity;
    size_t size;
} TokenArray;

int Append(TokenArray *p_tokenArray, Token token) {

    if (p_tokenArray == NULL) {
        fprintf(stderr, "Invalid pointer: %s\n", MSG_TOKENARRAY_INVPTR);
        return ERR_TOKENARRAY_INVPTR;
    }

    if (p_tokenArray->capacity == 0) {
        fprintf(stderr, "Invalid capacity: %s\n", MSG_TOKENARRAY_INVCAP);
        return ERR_TOKENARRAY_INVCAP;
    }

    if (p_tokenArray->size == p_tokenArray->capacity) {
        Token *dest;
        if (p_tokenArray->capacity > SIZE_MAX / sizeof *dest / 2) {
            fprintf(stderr, "Memory allocation error: %s\n", MSG_TOKENARRAY_CAPOVERFLOW);
            return ERR_TOKENARRAY_CAPOVERFLOW;
        }
        
        dest = malloc(sizeof *dest * p_tokenArray->capacity * 2);
        
        if (dest == NULL) {
            fprintf(stderr, "Memory allocation error: %s\n", MSG_TOKENARRAY_MEMORY_ALLOCION);
            return ERR_TOKENARRAY_MEMORY_ALLOCION;
        }

        p_tokenArray->capacity *= 2;
        memcpy(dest, p_tokenArray->value, sizeof *dest * (p_tokenArray->size));
        free(p_tokenArray->value);
        p_tokenArray->value = dest;
    }

    p_tokenArray->value[p_tokenArray->size] = token;
    p_tokenArray->size++;

    return CODE_OK;
}

int TokenArrayConstruct(TokenArray *p_tokenArray) {
    
    if (p_tokenArray == NULL) {
        fprintf(stderr, "Invalid pointer: %s\n", MSG_TOKENARRAY_INVPTR);
        return ERR_TOKENARRAY_INVPTR;
    }

    p_tokenArray->capacity = 0;
    p_tokenArray->size = 0;
    p_tokenArray->value = malloc(sizeof *p_tokenArray->value * TOKENARRAY_INIT_CAP);

    if (p_tokenArray->value == NULL) {
        fprintf(stderr, "Memory allocation error: %s\n", MSG_TOKENARRAY_MEMORY_ALLOCION);
        return ERR_TOKENARRAY_MEMORY_ALLOCION;
    }

    p_tokenArray->capacity = TOKENARRAY_INIT_CAP;
    
    return CODE_OK;
}

int TokenArrayDeconstruct(TokenArray *p_tokenArray) {

    if (p_tokenArray == NULL) {
        fprintf(stderr, "Invalid pointer: %s\n", MSG_TOKENARRAY_INVPTR);
        return ERR_TOKENARRAY_INVPTR;
    }

    free(p_tokenArray->value);
    p_tokenArray->value = NULL;
    p_tokenArray->capacity = 0;
    p_tokenArray->size = 0;

    return CODE_OK;
}

int TestTokenArray(void) {

    TokenArray tokenArray = {0};
    int signal = TokenArrayConstruct(&tokenArray);
    if (signal)
        return signal;
    
    Token token = {0};
    int signalAppend;
    bool ok = true;
    for (int i = 0; i < 64 && ok; i++) {
        signalAppend = Append(&tokenArray, token);
        if (signalAppend != CODE_OK) {
            fprintf(stderr, "Something went wrong\n");
            ok = false;
        }
    }

    printf("TokenArray capacity = %zu\n", tokenArray.capacity);

    signal = TokenArrayDeconstruct(&tokenArray);
    if (signal)
        return signal;

    return ok ? CODE_OK : signalAppend;
}