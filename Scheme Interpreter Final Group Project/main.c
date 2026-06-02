#include "parser.h"
#include "tokenizer.h"
#include "talloc.h"
#include <stdio.h>
#include <stdlib.h>
#include "value.h"
#include "linkedlist.h"
#include "vector.h"
#include "interpreter.h"

int main(void) {
   Value *list = tokenize();
   Value *tree = parse(list);
   interpret(tree);
   tfree();
   return 0;
}