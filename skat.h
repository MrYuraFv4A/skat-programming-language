#ifndef SKAT_H
#define SKAT_H

#include <stddef.h>
#include <stdio.h>

#define CODE_ERR -1
#define CODE_OK 0

/* main.c */

#define ERR_MAIN_INVARGC 101

/* source_file.c */

typedef struct {
        char *data;
        size_t len;
        char *path;
} SourceFile;

#define ERR_SRC_FAILEDFOPEN_FR 201
#define ERR_SRC_MEMORY_ALLOCATION 202
#define ERR_SRC_FREAD 203
#define ERR_DYNAMICARRAY_OUTOFBOUNDS 204

int SourceFileLoad(SourceFile *p_src, const char *path);
int SourceFileFree(SourceFile *p_src);

/* dynamic_array.c */

typedef struct {
        void *value;
        size_t elemSize;
        size_t capacity;
        size_t size;
} DynamicArray;

int DynamicArrayArrNullCheck(DynamicArray *p_arr);

int Append(DynamicArray *p_arr, void *el);
int DynamicArrayConstruct(DynamicArray *p_arr, size_t elemSize);
int DynamicArrayDeconstruct(DynamicArray *p_arr);
int TestDynamicArray(void);

/* status.c */

#define ERR_STATUS_UNKNOWN 301

int StatusPrint(int code);

/* sorbet_error.c */
typedef struct {
        size_t pos;
        size_t len;
        unsigned int line;
        int code;
        char *msg;
        SourceFile *file;
} SorbetError;

SorbetError MakeError(int code, size_t pos, size_t len, unsigned int line, SourceFile *file);
int SorbetListError(DynamicArray *p_arr);

/* Token.c */

#define ERR_DYNAMICARRAY_MEMORY_ALLOCION 401
#define ERR_DYNAMICARRAY_INVCAP 402
#define ERR_DYNAMICARRAY_INVPTR 403
#define ERR_DYNAMICARRAY_CAPOVERFLOW 404
#define ERR_DYNAMICARRAY_INVELEMSIZE 405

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

        ASSIGNMENT,
        PLUS_ASSIGNMENT,
        MINUS_ASSIGNMENT,
        DIVIDE_ASSIGNMENT,
        MULTIPLY_ASSIGNMENT,
        POWER_ASSIGNMENT,

        BIGGER,
        SMALLER,
        EQUAL,
        BIGGER_OR_EQUAL,
        SMALLER_OR_EQUAL,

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
        size_t pos;
        size_t len;
        unsigned int line;
        TokenType tokenType;
} Token;

int GetToken(DynamicArray *p_arr, Token *p_token, size_t index);
Token MakeToken(size_t pos, size_t len, unsigned int line, TokenType tokenType);
char *TokenTypeToString(TokenType tokenType);

/* lexer.c */

#define ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED 501
#define ERR_LEXER_UNKNOWN_OP 502
#define ERR_LEXER_TOOMANYDOTS 503

int SliceToTokens(SourceFile src, DynamicArray *p_tokenArray, DynamicArray *p_errArray);

#endif
