#include <stdio.h>
#include <string.h>

#include "msgs.h"
#include "skat.h"

#define OPS "+-*=><~$:^%&|"
#define DIGITS "0123456789."
#define PARENTHESES "()[]{}"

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

        if (!(**cur == '*' && (*cur)[1] == '/'))
                return ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED;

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

int HandleSlash(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int *line) {

        if ((*cur)[1] == '/') {
                HandleSingleLineComment(cur);
                *line += **cur == '\n';
        } else if ((*cur)[1] == '*') {
                int status = HandleMultiLineComment(cur, line);
                if (status)
                        return status;
        } else if ((*cur)[1] == '=') {
                Token token = MakeToken(*cur - data, 1, *line, DIVIDE_ASSIGNMENT);
                Append(p_tokenArray, &token);
                ++*cur;
        } else {
                Token token = MakeToken(*cur - data, 1, *line, DIVIDE);
                Append(p_tokenArray, &token);
        }
        return CODE_OK;
}

int HandleDigits(char **cur, DynamicArray *p_tokenArray, char *data, unsigned int line) {

        size_t len = 1;
        unsigned int dotCount = 0;
        while (strchr(DIGITS, **cur)) {
                dotCount += **cur == '.';
                ++*cur;
                len++;
        }

        int status = CODE_OK;
        Token token = {0};
        token.pos = *cur - data - len;
        token.len = len;
        token.line = line;

        if (dotCount == 1)
                token.tokenType = FLOAT;
        else if (dotCount == 0)
                token.tokenType = INT;
        else
                status = ERR_LEXER_TOOMANYDOTS;

        Append(p_tokenArray, &token);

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
        } else if (strchr(DIGITS, **cur)) {
                status = HandleDigits(cur, p_tokenArray, p_src->data, *p_line);
                if (status)
                        return status;
        } else if (**cur == '"' || **cur == '\'') {
                /* strings */
        } else {
                /* ids */
        }

        return status;
}

int OnSyntaxError(SourceFile *p_src, DynamicArray *p_tokenArray, DynamicArray *p_errArray,
                  int statusIn, char *startChar, unsigned int *p_line, unsigned int startLine) {

        int len = 0;
        Token token = {0};
        size_t pos = 0;
        int status = GetLastToken(p_tokenArray, &token);
        if (status)
                return status;

        if (statusIn == ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED) {
                pos = startChar - p_src->data;
                *p_line = startLine;
                len = 2;
                goto append_error;
        }

        pos = startChar - p_src->data;
        len = token.len;

append_error:
        SorbetError err = MakeError(statusIn, pos, len, *p_line, p_src);
        Append(p_errArray, &err);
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
                        status = OnSyntaxError(p_src, p_tokenArray, p_errArray, status,
                                               startChar, &line, startLine);
                }

                cur++;
        }

        if (status)
                return status;

        if (errorOccurred)
                return CODE_ERR;

        return CODE_OK;
}