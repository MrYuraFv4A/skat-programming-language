#include <stdio.h>
#include <string.h>

#include "skat.h"
#include "msgs.h"

#define MATH_LOG_OPS "+-*/=><"

int SliceToTokens(SourceFile src, DynamicArray *p_tokenArray) {

  size_t i = 0;
  size_t len = 1;
  Token token = {0};

  while(src.data[i] != EOF) {
    if (src.data[i] == ' ');
    else if (src.data[i] == '/') {
      switch (src.data[i + 1] == '/') {
        case '+'
      }
    }
    else if (strchr(MATH_LOG_OPS, src.data[i])) {
      
    } else {
      /* ids */
    }

    curSym++;
  }

  return CODE_OK;
}

int HandeSingleCharOp(char *data, size_t *p_i, Token *p_token) {

  switch (data[*p_i]) {
    case '+':
    case '-':
    case '*':
    case '/':

      break;
    default:
      break;
  }

  return CODE_OK;
}

int HandleDoubleCharOp(void) {

  return CODE_OK;
}
