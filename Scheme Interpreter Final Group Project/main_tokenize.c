#include <stdio.h>
#include <stdlib.h>
#include "value.h"
#include <assert.h>
#include "talloc.h"
#include "tokenizer.h"


int main(void) {
   Value *list = tokenize();
   displayTokens(list);
   tfree();
   return 0;
}