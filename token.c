#include "skat.h"
#include "msgs.h"

int GetToken(DynamicArray *p_arr, Token *p_token, size_t index) {

    int status = DynamicArrayArrNullCheck(p_arr);
    if (status)
        return status;

    if (p_token == NULL) {
        fprintf(stderr, "NULL ptr on p_token: %s\n", MSG_DYNAMICARRAY_INVPTR);
        return ERR_DYNAMICARRAY_INVPTR;
    }

    if (index >= p_arr->size) {
        fprintf(stderr, "Error while executing GetToken: tried to get an element out of DynamicArray bounds\n");
        return -1;
    }

    *p_token = ((Token *)p_arr->value)[index];
    return CODE_OK;
}

Token MakeToken(size_t pos, size_t len, unsigned int line, TokenType tokenType) {

  Token token = {
    pos,
    len,
    line,
    tokenType
  };  
  return token;
}
