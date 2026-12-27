#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "skat.h"

#define OPS "+-*=><~$:^%&|.,"
#define DIGITS "0123456789."
#define PARENTHESES "()[]{}"
#define DISALLOWED_IN_ID "'\"`\\/\" \t"

void HandleSingleLineComment(char **cur) {

        while (**cur != '\n' && **cur != '\0')
                ++*cur;
}

int HandleMultiLineComment(char **cur, unsigned int *p_line) {

        int status = CODE_OK;
        *cur += 2;
        while (**cur != '\0' && (*cur)[1] != '\0' &&
               !(**cur == '*' && (*cur)[1] == '/') &&
               status == CODE_OK) {
                if (**cur == '/' && (*cur)[1] == '*') {
                        status = HandleMultiLineComment(cur, p_line);
                        continue;
                }
                *p_line += **cur == '\n';
                ++*cur;
        }

        if (status)
                return status;

        if (!(**cur == '*' && (*cur)[1] == '/')) {
                ++*cur;
                return ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED;
        }

        ++*cur;

        return CODE_OK;
}

int HandleSingleCharOp(char **cur, Token *p_token) {

        switch (**cur) {
        case '+':
                p_token->tokenType = PLUS;
                break;

        case '-':
                p_token->tokenType = MINUS;
                break;

        case '*':
                p_token->tokenType = MULTIPLY;
                break;

        case '=':
                p_token->tokenType = ASSIGNMENT;
                break;

        case '>':
                p_token->tokenType = BIGGER;
                break;

        case '<':
                p_token->tokenType = SMALLER;
                break;

        case ':':
                p_token->tokenType = COLON;
                break;

        case '$':
                p_token->tokenType = CALL;
                break;

        case '%':
                p_token->tokenType = ADDRESS;
                break;

        case '^':
                p_token->tokenType = DEREFERENCE;
                break;

        case '~':
                p_token->tokenType = TILDA;
                break;

        case '&':
                p_token->tokenType = AND;
                break;

        case '|':
                p_token->tokenType = OR;
                break;

        case '!':
                p_token->tokenType = NOT;
                break;

        case '@':
                p_token->tokenType = OTHER;
                break;

        case '.':
                p_token->tokenType = ACCESS;
                break;

        case ',':
                p_token->tokenType = ENUM_DIVIDER;
                break;

        default:
                return ERR_LEXER_UNKNOWN_OP;
        }

        return CODE_OK;
}

int HandleDoubleCharOp(char **cur, Token *p_token) {

        if (**cur == '*' && (*cur)[1] == '*')
                p_token->tokenType = POWER;

        else if (**cur == '+' && (*cur)[1] == '=')
                p_token->tokenType = PLUS_ASSIGNMENT;
        else if (**cur == '-' && (*cur)[1] == '=')
                p_token->tokenType = MINUS_ASSIGNMENT;
        else if (**cur == '*' && (*cur)[1] == '=')
                p_token->tokenType = MULTIPLY_ASSIGNMENT;

        else if (**cur == '>' && (*cur)[1] == '=')
                p_token->tokenType = BIGGER_OR_EQUAL;
        else if (**cur == '<' && (*cur)[1] == '=')
                p_token->tokenType = SMALLER_OR_EQUAL;
        else if (**cur == '=' && (*cur)[1] == '=')
                p_token->tokenType = EQUAL;

        else if (**cur == '+' && (*cur)[1] == '+')
                p_token->tokenType = INCREMENT;
        else if (**cur == '-' && (*cur)[1] == '-')
                p_token->tokenType = DECREMENT;

        else if (**cur == '<' && (*cur)[1] == '-')
                p_token->tokenType = ARROW_LEFT;
        else if (**cur == '-' && (*cur)[1] == '>')
                p_token->tokenType = ARROW_RIGHT;

        else
                return CODE_WRONGWAY;

        return CODE_OK;
}

int HandleMathLogOp(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int line) {

        Token token = {0};
        token.pos = *cur - data;
        token.line = line;
        int status;
        if (strchr(OPS, (*cur)[1])) {
                status = HandleDoubleCharOp(cur, &token);
                if (status == CODE_WRONGWAY)
                        goto single_char_op;
                token.len = 2;
                ++*cur;
        } else {
        single_char_op:
                status = HandleSingleCharOp(cur, &token);
                token.len = 1;
        }

        Append(p_tokenArray, &token);

        return status;
}

int HandleSlash(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int *p_line) {

        if ((*cur)[1] == '/') {
                HandleSingleLineComment(cur);
                *p_line += **cur == '\n';
        } else if ((*cur)[1] == '*') {
                int status = HandleMultiLineComment(cur, p_line);
                if (status)
                        return status;
        } else if ((*cur)[1] == '=') {
                Token token = MakeToken(*cur - data, 1, *p_line, DIVIDE_ASSIGNMENT);
                Append(p_tokenArray, &token);
                ++*cur;
        } else {
                Token token = MakeToken(*cur - data, 1, *p_line, DIVIDE);
                Append(p_tokenArray, &token);
        }
        return CODE_OK;
}

int HandleParentheses(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int line) {

        int tokenType;
        switch (**cur) {
        case '(':
                tokenType = PARENT_L;
                break;

        case ')':
                tokenType = PARENT_R;
                break;

        case '[':
                tokenType = BRACE_L;
                break;

        case ']':
                tokenType = BRACE_R;
                break;

        case '{':
                tokenType = CURLY_L;
                break;

        case '}':
                tokenType = CURLY_R;
                break;

        default:
                return CODE_ERR;
        }

        Token token = MakeToken(*cur - data, 1, line, tokenType);
        int status = Append(p_tokenArray, &token);

        return status;
}

int HandleDigits(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int line) {

        size_t len = 0;
        unsigned int dotCount = 0;
        while (strchr(DIGITS, **cur)) {
                dotCount += **cur == '.';
                ++*cur;
                len++;
        }
        Token token = {0};
        token.pos = *cur - data - len;
        token.len = len;
        token.line = line;

        if (dotCount == 1)
                token.tokenType = FLOAT;
        else if (dotCount == 0)
                token.tokenType = INT;
        else
                return ERR_LEXER_TOOMANYDOTS;

        int status = Append(p_tokenArray, &token);

        return status;
}

int HandleString(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int *p_line) {

        ++*cur;
        size_t len = 0; /* quotes included */

        while (**cur != '\0' && **cur != '"') {
                *p_line += **cur == '\n';
                len++;
                ++*cur;
        }

        if (**cur != '"')
                return ERR_LEXER_STRING_NOT_CLOSED;

        Token token = {0};
        token.pos = *cur - data - len;
        token.len = len;
        token.line = *p_line;
        token.tokenType = STRING;

        int status = Append(p_tokenArray, &token);

        return status;
}

int GetTokenTypeFromId(char *data, Token *p_token) {

        char *value = MallocTokenValue(*p_token, data);
        if (value == NULL)
                return CODE_ERR;

        if (p_token->len == 3 && strncmp("new", value, p_token->len) == 0)
                p_token->tokenType = VAR;
        else if (p_token->len == 4 && strncmp("link", value, p_token->len) == 0)
                p_token->tokenType = LINK;
        else if (p_token->len == 9 && strncmp("determine", value, p_token->len) == 0)
                p_token->tokenType = DETERMINE;
        else if (p_token->len == 8 && strncmp("override", value, p_token->len) == 0)
                p_token->tokenType = OVERRIDE;
        else if (p_token->len == 7 && strncmp("virtual", value, p_token->len) == 0)
                p_token->tokenType = VIRTUAL;
        else if (p_token->len == 6 && strncmp("public", value, p_token->len) == 0)
                p_token->tokenType = PUBLIC;
        else if (p_token->len == 5 && strncmp("class", value, p_token->len) == 0)
                p_token->tokenType = CLASS;
        else if (p_token->len == 4 && strncmp("enum", value, p_token->len) == 0)
                p_token->tokenType = ENUM;
        else if (p_token->len == 3 && strncmp("mod", value, p_token->len) == 0)
                p_token->tokenType = MOD;
        else if (p_token->len == 3 && strncmp("cmp", value, p_token->len) == 0)
                p_token->tokenType = CMP;
        else if (p_token->len == 3 && strncmp("xor", value, p_token->len) == 0)
                p_token->tokenType = XOR;
        else if (p_token->len == 4 && strncmp("null", value, p_token->len) == 0)
                p_token->tokenType = LITERALLY_NULL;
        else if (p_token->len == 6 && strncmp("return", value, p_token->len) == 0)
                p_token->tokenType = RETURN;

        else if (p_token->len == 4 && strncmp("int8", value, p_token->len) == 0)
                p_token->tokenType = INT8_TYPE;
        else if (p_token->len == 5 && strncmp("int32", value, p_token->len) == 0)
                p_token->tokenType = INT32_TYPE;
        else if (p_token->len == 5 && strncmp("int64", value, p_token->len) == 0)
                p_token->tokenType = INT64_TYPE;
        else if (p_token->len == 5 && strncmp("uint8", value, p_token->len) == 0)
                p_token->tokenType = UINT8_TYPE;
        else if (p_token->len == 6 && strncmp("uint32", value, p_token->len) == 0)
                p_token->tokenType = UINT32_TYPE;
        else if (p_token->len == 6 && strncmp("uint64", value, p_token->len) == 0)
                p_token->tokenType = UINT64_TYPE;
        else if (p_token->len == 7 && strncmp("float32", value, p_token->len) == 0)
                p_token->tokenType = FLOAT32_TYPE;
        else if (p_token->len == 7 && strncmp("float64", value, p_token->len) == 0)
                p_token->tokenType = FLOAT64_TYPE;
        else if (p_token->len == 4 && strncmp("char", value, p_token->len) == 0)
                p_token->tokenType = CHAR_TYPE;
        else if (p_token->len == 6 && strncmp("kleene", value, p_token->len) == 0)
                p_token->tokenType = KLEENE_TYPE;

        else if (p_token->len == 2 && strncmp("if", value, p_token->len) == 0)
                p_token->tokenType = IF;
        else if (p_token->len == 4 && strncmp("else", value, p_token->len) == 0)
                p_token->tokenType = ELSE;
        else if (p_token->len == 7 && strncmp("default", value, p_token->len) == 0)
                p_token->tokenType = DEFAULT;

        else
                p_token->tokenType = ID;

        free(value);
        value = NULL;

        return CODE_OK;
}

int HandleId(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int line) {

        size_t len = 0;

        while (!(**cur == '\0' || **cur == '\n') &&
               !(strchr(PARENTHESES, **cur) || strchr(OPS, **cur) || strchr(DISALLOWED_IN_ID, **cur))) {
                len++;
                ++*cur;
        }

        Token token = {0};
        token.pos = *cur - data - len;
        token.len = len;
        token.line = line;

        --*cur;

        int status = GetTokenTypeFromId(data, &token);
        if (status)
                return status;

        status = Append(p_tokenArray, &token);

        printf("%s %zu\n", TokenTypeToString(token.tokenType), *cur - data);

        return status;
}

int Handle(SourceFile *p_src, DynamicArray *p_tokenArray, char **cur, unsigned int *p_line) {

        int status = CODE_OK;

        if (**cur == ' ')
                ;
        else if (**cur == '\n')
                ++*p_line;
        else if (**cur == '/') {
                status = HandleSlash(cur, p_tokenArray, p_src->data, p_line);
                if (status)
                        return status;
        } else if (strchr(OPS, **cur)) {
                status = HandleMathLogOp(cur, p_tokenArray, p_src->data, *p_line);
                if (status)
                        return status;
        } else if (strchr(PARENTHESES, **cur)) {
                status = HandleParentheses(cur, p_tokenArray, p_src->data, *p_line);
                if (status)
                        return status;
        } else if (strchr(DIGITS, **cur)) {
                status = HandleDigits(cur, p_tokenArray, p_src->data, *p_line);
                if (status)
                        return status;
        } else if (**cur == '"') {
                status = HandleString(cur, p_tokenArray, p_src->data, p_line);
                if (status)
                        return status;
        } else {
                status = HandleId(cur, p_tokenArray, p_src->data, *p_line);
                if (status)
                        return status;
        }

        return status;
}

int OnSyntaxError(SourceFile *p_src, DynamicArray *p_errArray,
                  int statusIn, char *startChar, unsigned int line,
                  char *cur) {

        size_t len = cur - startChar;
        size_t pos = 0;

        pos = startChar - p_src->data;

        SorbetError err = MakeError(statusIn, pos, len, line, p_src);
        int status = Append(p_errArray, &err);
        return status;
}

int SliceToTokens(SourceFile *p_src, DynamicArray *p_tokenArray, DynamicArray *p_errArray) {

        int status = DynamicArrayArrNullCheck(p_tokenArray);
        if (status)
                return status;

        if ((status = DynamicArrayArrNullCheck(p_errArray)))
                return status;

        char *cur = p_src->data;
        unsigned int line = 1;
        bool errorOccurred = false;

        while (*cur != '\0' && status == CODE_OK) {
                char *startChar = cur;
                unsigned int startLine = line;

                status = Handle(p_src, p_tokenArray, &cur, &line);
                if (status) {
                        errorOccurred = true;
                        status = OnSyntaxError(p_src, p_errArray, status,
                                               startChar, startLine, cur);
                }

                cur++;
        }

        if (status)
                return status;

        if (errorOccurred)
                return CODE_ERR;

        return CODE_OK;
}