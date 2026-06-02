#include <stdlib.h>
#include "value.h"

#ifndef PARSER_H
#define PARSER_H

/*
 * parse takes in a linked list of tokens (output of tokenizer) 
 * and return a pointer to a parse tree representing the program.
*/
Value *parse(Value *tokens);

/*
 * printTree should display a parse tree using parens in tree notation. that looks like sceam code. 
*/

 void printTree(Value *tree);

#endif 