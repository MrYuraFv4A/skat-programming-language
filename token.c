#include <stdlib.h>
#include <string.h>

#include "skat.h"

int GetToken(DynamicArray *p_arr, Token *p_token, size_t index) {

        int status = DynamicArrayArrNullCheck(p_arr);
        if (status)

                return status;

        if (p_token == NULL)
                return ERR_DYNAMICARRAY_INVPTR;

        if (index >= p_arr->size)
                return ERR_DYNAMICARRAY_OUTOFBOUNDS;

        *p_token = ((Token *)p_arr->value)[index];
        return CODE_OK;
}

Token MakeToken(size_t pos, size_t len, unsigned int line, TokenType tokenType) {

        Token token = {pos, len, line, tokenType};
        return token;
}

int GetLastToken(DynamicArray *p_arr, Token *dest) {

        int status = GetToken(p_arr, dest, p_arr->size - 1);
        if (status)
                return CODE_ERR;

        return CODE_OK;
}

char *TokenTypeToString(TokenType tokenType) {

        switch (tokenType) {
        case INVALID_TOKENTYPE:
                return "INVALID_TOKENTYPE";
        case ID:
                return "ID";
        case STRING:
                return "STRING";
        case INT:
                return "INT";
        case FLOAT:
                return "FLOAT";
        case PLUS:
                return "PLUS";
        case MINUS:
                return "MINUS";
        case MULTIPLY:
                return "MULTIPLY";
        case DIVIDE:
                return "DIVIDE";
        case POWER:
                return "POWER";
        case ASSIGNMENT:
                return "ASSIGNMENT";
        case PLUS_ASSIGNMENT:
                return "PLUS_ASSIGNMENT";
        case MINUS_ASSIGNMENT:
                return "MINUS_ASSIGNMENT";
        case DIVIDE_ASSIGNMENT:
                return "DIVIDE_ASSIGNMENT";
        case MULTIPLY_ASSIGNMENT:
                return "MULTIPLY_ASSIGNMENT";
        case POWER_ASSIGNMENT:
                return "POWER_ASSIGNMENT";
        case BIGGER:
                return "BIGGER";
        case SMALLER:
                return "SMALLER";
        case EQUAL:
                return "EQUAL";
        case BIGGER_OR_EQUAL:
                return "BIGGER_OR_EQUAL";
        case SMALLER_OR_EQUAL:
                return "SMALLER_OR_EQUAL";
        case COLON:
                return "COLON";
        case BRACE_L:
                return "BRACE_L";
        case BRACE_R:
                return "BRACE_R";
        case PARENT_L:
                return "PARENT_L";
        case PARENT_R:
                return "PARENT_R";
        case CALL:
                return "CALL";
        case DETERMINE:
                return "DETERMINE";
        case OVERRIDE:
                return "OVERRIDE";
        case VIRTUAL:
                return "VIRTUAL";
        case VAR:
                return "VAR";
        case MOD:
                return "MOD";
        case AND:
                return "AND";
        case OR:
                return "OR";
        case NOT:
                return "NOT";
        case XOR:
                return "XOR";
        case CMP:
                return "CMP";
        case LINK:
                return "LINK";
        case OTHER:
                return "OTHER";
        case PUBLIC:
                return "PUBLIC";
        case ENUM:
                return "ENUM";
        case TILDA:
                return "TILDA";
        case DEREFERENCE:
                return "DEREFERENCE";
        case ADDRESS:
                return "ADDRESS";
        case CLASS:
                return "CLASS";
        case LITERALLY_NULL:
                return "NULL";
        case RETURN:
                return "RETURN";
        case INT8_TYPE:
                return "INT8_TYPE";
        case INT32_TYPE:
                return "INT32_TYPE";
        case INT64_TYPE:
                return "INT64_TYPE";
        case UINT8_TYPE:
                return "UINT8_TYPE";
        case UINT32_TYPE:
                return "UINT32_TYPE";
        case UINT64_TYPE:
                return "UINT64_TYPE";
        case FLOAT32_TYPE:
                return "FLOAT32_TYPE";
        case FLOAT64_TYPE:
                return "FLOAT64_TYPE";
        case CHAR_TYPE:
                return "CHAR_TYPE";
        case KLEENE_TYPE:
                return "KLEENE_TYPE";
        case CURLY_L:
                return "CURLY_L";
        case CURLY_R:
                return "CURLY_R";
        case IF:
                return "IF";
        case ELSE:
                return "ELSE";
        case DEFAULT:
                return "DEFAULT";
        default:
                return "Unknown tokenType";
        }
}

char *MallocTokenValue(Token token, char *data) {

        char *value = malloc(token.len + 1);
        if (value == NULL) {
                perror("malloc");
                return NULL;
        }

        value[token.len] = '\0';
        memcpy(value, data + token.pos, token.len);

        return value;
}

int PrintToken(Token token, char *data) {

        char *value = MallocTokenValue(token, data);
        printf("%16s", value);
        printf(" | pos: %4zu | len: %2zu | line: %3u | type: %s\n", token.pos, token.len, token.line,
               TokenTypeToString(token.tokenType));

        free(value);
        value = NULL;

        return CODE_OK;
}

int ListTokens(DynamicArray *p_arr, char *data) {

        int status = DynamicArrayArrNullCheck(p_arr);
        if (status)
                return status;

        Token token = {0};
        for (size_t i = 0; i < p_arr->size && status == CODE_OK; i++) {
                status = GetToken(p_arr, &token, i);
                if (status)
                        continue;

                PrintToken(token, data);
        }

        return status;
}