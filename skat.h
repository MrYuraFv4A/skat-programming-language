#ifndef SKAT_H
#define SKAT_H

#include <stddef.h>
#include <stdio.h>

#include "node.h"

#define CODE_WRONGWAY -2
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
int SourceFileConstruct(SourceFile **p2_src, const char *path);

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
        INVALID_TOKENTYPE,

        ID,

        STRING,

        INT,
        FLOAT,

        PLUS,
        MINUS,
        MULTIPLY,
        DIVIDE,
        POWER,

        MOD,

        INCREMENT,
        DECREMENT,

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
        CMP,

        AND,
        OR,
        NOT,
        XOR,
        OTHER,

        COLON,
        TILDA,

        ARROW_LEFT,
        ARROW_RIGHT,

        PARENT_L, //(
        PARENT_R,
        BRACE_L, //[
        BRACE_R,
        CURLY_L, //{
        CURLY_R,

        CALL,

        CLASS,

        DEREFERENCE,
        ADDRESS,

        DETERMINE,
        OVERRIDE,
        VIRTUAL,

        VAR,
        LINK,

        PUBLIC,

        ACCESS,
        ENUM_DIVIDER,

        ENUM,

        LITERALLY_NULL,
        RETURN,

        INT8_TYPE,
        INT32_TYPE,
        INT64_TYPE,
        UINT8_TYPE,
        UINT32_TYPE,
        UINT64_TYPE,
        FLOAT32_TYPE,
        FLOAT64_TYPE,
        CHAR_TYPE,
        KLEENE_TYPE,

        IF,
        ELSE,
        DEFAULT,
} TokenType;

typedef struct {
        size_t pos;
        size_t len;
        unsigned int line;
        TokenType tokenType;
} Token;

int GetToken(DynamicArray *p_arr, Token *p_token, size_t index);
Token MakeToken(size_t pos, size_t len, unsigned int line, TokenType tokenType);
int GetLastToken(DynamicArray *p_arr, Token *dest);
char *TokenTypeToString(TokenType tokenType);
int ListTokens(DynamicArray *p_arr, char *data);
char *MallocTokenValue(Token token, char *data);

/* lexer.c */

#define ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED 501
#define ERR_LEXER_UNKNOWN_OP 502
#define ERR_LEXER_TOOMANYDOTS 503
#define ERR_LEXER_STRING_NOT_CLOSED 504

int SliceToTokens(SourceFile *p_src, DynamicArray *p_tokenArray, DynamicArray *p_errArray);

/* linked_array.c */

typedef struct {
        NodeArrayElement *next;
        NodeArrayElement *next;
        Node *value;
} NodeArrayElement; // do I really need it?

#endif