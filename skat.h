#ifndef SKAT_H
#define SKAT_H

#define CODE_ERR -1
#define CODE_OK 0

/* Token.c */

#define ERR_TOKENARRAY_MEMORY_ALLOCION 1
#define ERR_TOKENARRAY_INVCAP 2
#define ERR_TOKENARRAY_INVPTR 3
#define ERR_TOKENARRAY_CAPOVERFLOW 4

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
    unsigned int pos;
    unsigned int len;
    TokenType tokenType;
} Token;

typedef struct {
    Token *value;
    size_t capacity;
    size_t size;
} TokenArray;


int TestTokenArray(void);

#endif
