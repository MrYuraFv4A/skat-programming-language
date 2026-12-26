#include "msgs.h"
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
        case FUNC:
                return "FUNC";
        case VAR:
                return "VAR";
        case TILDA:
                return "TILDA";
        case DEREFERENCE:
                return "DEREFERENCE";
        case ADDRESS:
                return "ADDRESS";
        default:
                return "Unknown tokenType";
        }
}

int PrintToken(Token token) {
        printf("Token: pos: %zu, len: %zu, line: %u, type: %s\n", token.pos, token.len, token.line,
               TokenTypeToString(token.tokenType));
        return CODE_OK;
}

int ListTokens(DynamicArray *p_arr) {

        int status = DynamicArrayArrNullCheck(p_arr);
        if (status)
                return status;

        Token token = {0};
        for (size_t i = 0; i < p_arr->size && status == CODE_OK; i++) {
                status = GetToken(p_arr, &token, i);
                if (status)
                        continue;

                PrintToken(token);
        }

        return status;
}