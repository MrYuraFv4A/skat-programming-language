#ifndef SKAT_H
#define SKAT_H

#include <stdio.h>
#include <stddef.h>

#define CODE_ERR -1
#define CODE_OK 0

/* main.c */

#define ERR_MAIN_INVARGC 101
#define ERR_MAIN_FAILEDFOPEN_FR 102

/* DynamicArray.c */

typedef struct {
    void *value;
    size_t elemSize;
    size_t capacity;
    size_t size;
} DynamicArray;

int Append(DynamicArray *p_arr, void *el);
int DynamicArrayConstruct(DynamicArray *p_arr, size_t elemSize);
int DynamicArrayDeconstruct(DynamicArray *p_arr);
int TestDynamicArray(void);

/* Token.c */

#define ERR_DYNAMICARRAY_MEMORY_ALLOCION 201
#define ERR_DYNAMICARRAY_INVCAP 202
#define ERR_DYNAMICARRAY_INVPTR 203
#define ERR_DYNAMICARRAY_CAPOVERFLOW 204
#define ERR_DYNAMICARRAY_INVELEMSIZE 205

typedef enum {
    ID,
    
    STRING,
    
    INT,
    FLOAT,

    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    POWER,
    ROOT,

    COLON,

    BRACE_L,
    BRACE_R,
    PARENT_L,
    PARENT_R,

    CALL,

    FUNC,
    VAR,
} TokenType;

typedef struct {
    FILE *origin;
    size_t pos;
    size_t len;
    TokenType tokenType;
} Token;

int GetToken(DynamicArray *p_arr, Token *p_token, size_t index);

/* lexer.c */

#define ERR_LEXER_CANTFSCANFCHAR 301

int SliceToTokens(FILE *fr, DynamicArray *p_tokenArray);

#endif