#include <stdio.h>
#include <string.h>

#include "skat.h"
#include "msgs.h"

#define MATH_OPS "+-*/="

void HandleSingleLineComment(char **cur) {
  
  while (**cur != '\n' && **cur != '\0')
    ++*cur;
}

int HandeMultiLineComment(char **cur, unsigned int *p_line) {
  
  *cur += 2;
  while ((*cur)[1] != '\0' && (*cur)[0] != '*' && (*cur)[1] != '/') {
    *p_line += **cur == '\n';
    ++*cur;
  }

  ++*cur;
  if (**cur == '\0')
    return ERR_LEXER_MULTILINE_COMMENT_NOT_CLOSED;

  return CODE_OK;
}

int HandeSingleCharOp(char **cur, Token *p_token) {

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

    case '/':
      p_token->tokenType = DIVIDE;
      break;

    default:
      break;
  }

  return CODE_OK;
}

int HandleDoubleCharOp(void) {

  return CODE_OK;
}

int SliceToTokens(SourceFile src, DynamicArray *p_tokenArray) {

  int status = CODE_OK;
  char *cur = src.data;
  size_t len;
  unsigned int line = 1;

  while(*cur != '\0') {
    len = 1;

    if (*cur == ' ');
    else if (*cur == '\n')
      line++;
    else if (*cur == '/') {
      if (cur[1] == '/') {
        HandleSingleLineComment(&cur);
        line += *cur == '\n';
      } else if (cur[1] == '*') {
        if (( status = HandeMultiLineComment(&cur, &line) ))
          return status;
      } else if (cur[1] == '=') {
        Token token = MakeToken(cur - src.data, len, line, DIVIDE_ASSIGNMENT); 
        Append(p_tokenArray, &token);
      } else {
        //if (( status = HandeSingleCharOp() ))
      }

    }
    else if (strchr(MATH_OPS, *cur)) {
      
    } else {
      /* ids */
    }

    cur++;
  }

  Token token = {0};

  for (size_t i = 0; i < p_tokenArray->size && status == CODE_OK; i++) {
    status = GetToken(p_tokenArray, &token, i);
    printf("[%lu] pos: %lu; line : %u; type: %d", i, token.pos, token.line, token.tokenType);
  }

  return status;
}
