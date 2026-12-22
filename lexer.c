#include <stdio.h>

#include "skat.h"

int SliceToTokens(TokenArray *p_tokenArray, FILE *fr) {

  char buff[1024], curSym = '';
  if (!fscanf(fr, "%c", curSym)) {
    /* ... */
  }

  return CODE_OK;
}
