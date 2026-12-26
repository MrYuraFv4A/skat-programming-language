#include <stdio.h>
#include <string.h>

#include "msgs.h"
#include "skat.h"

#define MATH_LOG_OPS "+-*=><"
#define DIGITS "0123456789."

void HandleSingleLineComment(char **cur) {

        while (**cur != '\n' && **cur != '\0')
                ++*cur;
}

int HandleMultiLineComment(char **cur, unsigned int *p_line) {

        *cur += 2;
        while ((*cur)[1] != '\0' && **cur != '*' && (*cur)[1] != '/') {
                if (**cur == '/' && (*cur)[1] != '*') {
                        printf("HandleMultiLineComment recursion: started on %c\n", **cur);
                        HandleMultiLineComment(cur, p_line);
                        printf("HandleMultiLineComment recursion: ended on %c\n", **cur);
                }
                *p_line += **cur == '\n';
                ++*cur;
        }

        ++*cur;
        printf("HandleMultiLineComment ended on %c\n", **cur);
        if (**cur == '\0')
                return ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED;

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
                if ((*cur)[1] == '*')
                        p_token->tokenType = POWER;
                else {
                        p_token->tokenType = MULTIPLY;
                        ++*cur;
                }
                break;

        case '>':
                p_token->tokenType = BIGGER;
                break;

        case '<':
                p_token->tokenType = SMALLER;
                break;

        default:
                return ERR_LEXER_UNKNOWN_OP;
        }

        return CODE_OK;
}

int HandleDoubleCharOp(char **cur, Token *p_token) {

        if (**cur == '+' && (*cur)[1] == '=')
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
        else
                return ERR_LEXER_UNKNOWN_OP;

        return CODE_OK;
}

int HandleMathLogOp(char **cur, DynamicArray *p_tokenArray, char *data) {

        Token token = {0};
        token.pos = *cur - data;
        int status;
        if (strchr(MATH_LOG_OPS, (*cur)[1])) {
                status = HandleDoubleCharOp(cur, &token);
                token.len = 1;
        } else {
                status = HandleSingleCharOp(cur, &token);
                token.len = 2;
        }

        Append(p_tokenArray, &token);

        return status;
}

int HandleSlash(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int *line) {

        int status;
        if ((*cur)[1] == '/') {
                HandleSingleLineComment(cur);
                *line += **cur == '\n';
        } else if ((*cur)[1] == '*') {
                status = HandleMultiLineComment(cur, line);
        } else if ((*cur)[1] == '=') {
                Token token = MakeToken(*cur - data, 1, *line, DIVIDE_ASSIGNMENT);
                Append(p_tokenArray, &token);
                ++*cur;
        } else {
                Token token = MakeToken(*cur - data, 1, *line, DIVIDE);
                Append(p_tokenArray, &token);
        }
        return status;
}

int HandleDigits(char **cur, DynamicArray *p_tokenArray) {

        size_t len = 1;
        unsigned int dotCount = 0;
        while (strchr(DIGITS, **cur)) {
                dotCount += **cur == '.';
                ++*cur;
                len++;
        }

        Token token = {0};
        token.pos = (size_t)(*cur - len);
        token.len = len;

        if (dotCount == 1)
                token.tokenType = FLOAT;
        else if (dotCount == 0)
                token.tokenType = INT;
        else
                return ERR_LEXER_TOOMANYDOTS;

        Append(p_tokenArray, &token);

        return CODE_OK;
}

int SliceToTokens(SourceFile src, DynamicArray *p_tokenArray, DynamicArray *p_errArray) {

        int status = DynamicArrayArrNullCheck(p_tokenArray);
        if (status)
                return status;

        if ((status = DynamicArrayArrNullCheck(p_errArray)))
                return status;

        char *cur = src.data;
        unsigned int line = 1;

        while (*cur != '\0') {

                if (*cur == ' ')
                        ;
                else if (*cur == '\n')
                        line++;
                else if (*cur == '/') {
                        if ((status = HandleSlash(&cur, p_tokenArray, src.data, &line))) {
                                SorbetError err = MakeError(status, cur - src.data, 1, line, &src);
                                Append(p_errArray, &err); /* Это очень тупо надо исправить */
                        }
                } else if (strchr(MATH_LOG_OPS, *cur)) {
                        if ((status = HandleMathLogOp(&cur, p_tokenArray, src.data))) {
                                SorbetError err = MakeError(status, cur - src.data, 1, line, &src);
                                Append(p_errArray, &err);
                        }
                } else if (strchr(DIGITS, *cur)) {
                        if ((status = HandleDigits(&cur, p_tokenArray))) {
                                SorbetError err = MakeError(status, cur - src.data, 1, line, &src);
                                Append(p_errArray, &err);
                        }
                } else if (*cur == '"' || *cur == '\'') {
                        /* strings */
                } else {
                        /* ids */
                }

                cur++;
        }

        if (status)
                return status;

        Token token = {0};

        for (size_t i = 0; i < p_tokenArray->size && status == CODE_OK; i++) {
                status = GetToken(p_tokenArray, &token, i);
                printf("[%llu] pos: %llu; line : %u; type: %s\n", i, token.pos, token.line, TokenTypeToString(token.tokenType));
        }

        return status;
}
