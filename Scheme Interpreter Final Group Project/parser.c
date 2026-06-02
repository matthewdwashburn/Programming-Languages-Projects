#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "value.h"
#include <assert.h>
#include "talloc.h"
#include "parser.h"
#include "linkedlist.h"
#include "vector.h"

/*
Takes in the current parse tree stack, a pointer to the paren depth counter, and one token. For any 
non close paren token, it pushes it onto the tree stack. If it's an open paren, it increments depth. 
For a close paren, it decrements depths, pops tokens off the stack until it reaches the last open 
paren, then pushes that resulting sub-list back onto the stack as a single node.
*/
Value *addToParseTree(Value *tree, int *depth, Value *token) {
    // If it's not a close type, add it to the stack
    if (token->type != CLOSE_TYPE) {
        // An open type will bring us to a deeper depth
        if (token->type == OPEN_TYPE) {
            (*depth)++;
        }
        return cons(token, tree);
    }

    else {
        // Close paren will bring us up a level
        (*depth)--;
        // Not every close paren had an open paren
        if (*depth < 0) { 
            printf("Syntax error: too many close parentheses\n");
            texit(1);
        }
        
        // Creates temp list to add popped items to
        Value *tempList = makeNull();

        // Pops everything until it reaches an open paren
        while(car(tree)->type != OPEN_TYPE) {
            tempList = cons(car(tree), tempList);
            tree = cdr(tree);
        }

        // Remove that open paren
        tree = cdr(tree);

        // Returned the reversed tempList since we just reversed it above
        return cons(tempList, tree);
    }
}

/* 
Takes in our Value linked list tokens, and returns a Value linked list parse tree 
using the addToParseTree function.
*/
Value *parse(Value *tokens){
    // Initialize a new parse tree
    Value *tree = makeNull();
    int depth = 0;

    // The current pointer will start at the top of the tokens LL
    Value *current = tokens;
    assert(current != NULL && "Error (parse): null pointer");

    // Each token node is added to the parse tree until the tokens list has been fully traversed
    while (!isNull(current)) {
        Value *token = car(current);
        tree = addToParseTree(tree, &depth, token);
        current = cdr(current);
    }

    // Not every open paren had a close paren, we end parsing stuck in some layer below the root
    if (depth != 0) {
        printf("Syntax error: too many open parentheses\n");
        texit(1); 
    }
    return reverse(tree);
}

void switching (Value *val){
    switch (val->type){
        case STR_TYPE:
            printf("\"%s\"", val->s);
            break;
        case INT_TYPE:
            printf("%d", val->i);
            break;
        case DOUBLE_TYPE:
            printf("%g", val->d);
            break;
        case BOOL_TYPE:
            printf("%s", (val->i == 1) ? "#t" : "#f");
            break;
        case SYMBOL_TYPE:
            printf("%s", val->s);
            break;
        default: //cons and null handled, shouldn't appear here
            printf("printTree error: invalid type");
            texit(1);
            break;
    }
}

/*
Takes in a parse tree and traverses it while printing all its values along the way.
Recursively calls itself to print every sub-tree.
*/
void printTree(Value *tree){
    Value *tempTree = tree;
    
    // Print until you reach a close paren
    while (tempTree->type != NULL_TYPE) {
        // Go into the first node of this tree
        Value *cur = car(tempTree);

        // If this node is a sub-tree, call printTree on it with surrounding parens
        if(cur->type == CONS_TYPE || cur->type == NULL_TYPE){
            printf("(");
            printTree(cur);
            printf(")");

            // Move to the next element in the sub-tree
            tempTree = cdr(tempTree);

            // Checks to see if we have an improper list
            // If so, print a dot, print the next item, then break
            if (tempTree->type != CONS_TYPE && tempTree->type != NULL_TYPE) {
                printf(" . ");
                switching(tempTree);
                break;
            }

            // If the next element int he sub tree is not a close paren, print a space
            if (tempTree->type != NULL_TYPE) {
                printf(" ");
            }

            continue;
        }
        
        // If this node is an element, print it
        switching(cur);
        // Move to the next element in the tree
        tempTree = cdr(tempTree);

        // Checks to see if we have an improper list
        // If so, print a dot, print the next item, then break
        if (tempTree->type != CONS_TYPE && tempTree->type != NULL_TYPE) {
            printf(" . ");
            switching(tempTree);
            break;
        }

        // If its not a close paren, print a space
        if (tempTree->type != NULL_TYPE) {
            printf(" ");
        }
    }
}
