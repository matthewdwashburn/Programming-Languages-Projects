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
#include "interpreter.h"
#include "tokenizer.h"

// helper function to print an evaluation error and exits
void evaluationError(char *errorMessage) {
    printf("%s\n", errorMessage);
    texit(1);
}

// makes a void value, used for define and other functions that don't return anything
Value *makeVoid() {
   Value *voidList = talloc(sizeof(Value));
   if (voidList == NULL) {
      texit(1);
   }
   voidList->type = VOID_TYPE;
   return voidList;
}
//helper functions to make true bool value
Value *makeTrue() {
    Value *result = makeNull();
    result->type = BOOL_TYPE;
    result->i = 1;
    return result;
}
//helper functions to make false bool value
Value *makeFalse() {
    Value *result = makeNull();
    result->type = BOOL_TYPE;
    result->i = 0;
    return result;
}

// Binds a set of symbols and arguments to a frame
void bindToFrame(Value *symbols, Value *args, Frame *frame) {
    Value *argsList = args;
    Value *symbolsList = symbols;

    if (symbols->type == SYMBOL_TYPE) {
        Value *newBinding = cons(symbols, args);
        frame->bindings = cons(newBinding, frame->bindings);
    }
    
    else {
        while(argsList->type == CONS_TYPE && symbolsList->type == CONS_TYPE) {
            Value *arg = car(argsList);
            Value *symbol = car(symbolsList);
            
            //symbol should be a symbol
            if (symbol->type != SYMBOL_TYPE) {
                evaluationError("evaluation error: Binding must be a symbol");
            }
            //push it to the frame 
            Value *result = arg;
            Value *newBinding = cons(symbol, result);
            frame->bindings = cons(newBinding, frame->bindings);

            argsList = cdr(argsList);
            symbolsList = cdr(symbolsList);
        }

        // Added test to make sure both lists are empty
        if (argsList->type != NULL_TYPE || symbolsList->type != NULL_TYPE) {
            evaluationError("evaluation error: Arity mismatch");
        }
    }
}

// helper function to make a new frame with a given parent
Frame* makeFrame(Frame *parent) {
    Frame *newFrame = talloc(sizeof(Frame));
    newFrame->parent = parent;
    newFrame->bindings = makeNull();
    return newFrame;
}

// Creates a lambda closure
Value *lambda(Value *function, Frame *frame) {

    if (car(function)->type != SYMBOL_TYPE) {
        // Check for malformed lambda expression
        if (function->type != CONS_TYPE || cdr(function)->type != CONS_TYPE) {
            evaluationError("evaluation error: Lambda malformed");
        }

        //Keeps track of seemed parameters to protect against duplicates
        Value *params = car(function);
        Value *seenParams = makeNull();
        while (params->type == CONS_TYPE) {
            // Makes sure the param is a symbol
            Value *param = car(params);
            if (param->type != SYMBOL_TYPE){
                evaluationError("evaluation error: Parameter must be a symbol");
            }
            
            // Checks current param with seen params
            Value *checking = seenParams;
            while (checking->type == CONS_TYPE){
                if (!strcmp(car(checking)->s, param->s)) {
                    evaluationError("evaluation error: Repeat param");
                }
                checking = cdr(checking);
            }
            seenParams = cons(param, seenParams);
            params = cdr(params);
        }

    }
    Value *newVal = makeNull();

    newVal->type = CLOSURE_TYPE;

    newVal->cl.args = car(function);
    newVal->cl.body = car(cdr(function));
    newVal->cl.parent = frame;

    return(newVal);
}

// Adds a new binding to the frame when define is called
Value *define(Value *function, Frame *frame) {
    // if (length(function) != 2 ) {
    //     // arg 2 should be quote
    //     if(length(function) == 3 && !strcmp(car(cdr(function)), "quote") || !strcmp(car(cdr(function)), "'")) {
    //         //we good 
    //         printf("define with quote\n");
    //     }//else we not good 
    //     evaluationError("evaluation error: too many arguments in define");
    // }

    // Check for malformed define expression
    if (function->type != CONS_TYPE || cdr(function)->type != CONS_TYPE) {
        evaluationError("evaluation error: must be cons types");
    }

    // Only allow top level defines
    if(frame->parent != NULL) {
        evaluationError("evaluation error: define must be in top frame");
    }

    Value *symbol = car(function);
    Value *expression = car(cdr(function));

    // Changed it to not use bindToFrame

    if (symbol->type != SYMBOL_TYPE) {
        evaluationError("evaluation error: Must be a symbol");
    }
    
    // Bind to frame
    Value *result = eval(expression, frame);
    Value *newBind = cons(symbol, result);
    frame->bindings = cons(newBind, frame->bindings);
    return makeVoid();
}

//looks up symbol for binding
Value* lookUpSymbol(Value *expr, Frame *frame) {
    assert(expr->type == SYMBOL_TYPE && "Error (lookUpSymbol): not a symbol");
    Frame *current = frame;
    while (current != NULL) {
        Value *bindings = current->bindings;
        while (bindings->type == CONS_TYPE) {
            Value *binding = car(bindings);
            //pair
            Value *symbol = car(binding);
            Value *value = cdr(binding);
            if(symbol->type == SYMBOL_TYPE && !strcmp(symbol->s, expr->s)) {
                return value;
            }
            bindings = cdr(bindings);
        }
        current = current->parent;
    }
    // printf("%s: ", expr->s);
    evaluationError("evaluation error: Symbol doesn't exist");
    return NULL;
}

Value *evalBegin(Value *args, Frame *frame) {
    if (length(args) == 0) {
        evaluationError("evaluation error: no arguments");
    }
    Value *ptr = args;
    Value *result = makeNull();
    while (ptr->type == CONS_TYPE) {
        result = eval(car(ptr), frame);
        ptr = cdr(ptr);
    }
    return result;
}

// Helper function that evaluates the arguments for apply
Value *evalArgs(Value *args, Frame *frame){
    if (args->type == NULL_TYPE){
        return makeNull();
    }
    else {
        return cons(eval(car(args), frame), evalArgs(cdr(args), frame));
    }
}

// helper function for eval to evaluate an if statement with intended args
Value* evalIf(Value *args, Frame *frame) {

    // Check for malformed if expression, allow only 2 args for if
    if (args->type != CONS_TYPE 
    || cdr(args)->type != CONS_TYPE
    || (cdr(cdr(args))->type == CONS_TYPE 
        && cdr(cdr(cdr(args)))->type != NULL_TYPE)) {
    evaluationError("evaluation error: Malformed if expression");
    }

    Value* testExpr = car(args);
    Value* thenExpr = car(cdr(args));
    //Value* elseExpr = car(cdr(cdr(args)));

    Value *testResult = eval(testExpr, frame);

    //eval testResult further to maybe get a flase
    if(testResult->type == BOOL_TYPE && testResult->i == 0) { // if it is false do 3rd
       //if there is a third arg then eval it otherwise return null? or 0
        if(cdr(cdr(args))->type == NULL_TYPE) {
            return makeVoid();
        }
        Value* elseExpr = car(cdr(cdr(args)));
        return eval(elseExpr, frame);
    } else { // if it is not false do 2nd
        return eval(thenExpr, frame);
    }
}

// helper function for eval to evaluate a let statement with intended args
Value *evalLet(Value *args, Frame *frame) {
    // Check for malformed let expression
    if (args->type != CONS_TYPE || cdr(args)->type != CONS_TYPE) {
        evaluationError("evaluation error: must be cons type in let");
    }
    Value *bindingsList = car(args);
    Value *body = cdr(args);

    Frame *newframe = makeFrame(frame);

    while(bindingsList->type == CONS_TYPE) {
        Value *binding = car(bindingsList);

        //binding should be a pair of symbol and value 
        if (binding->type != CONS_TYPE ||
             cdr(binding)->type != CONS_TYPE ||
              cdr(cdr(binding))->type != NULL_TYPE) {
            evaluationError("evaluation error: Binding input not valid");
        }
        
        Value *symbol = car(binding);
        Value *value = car(cdr(binding));
        //symbol should be a symbol
        if (symbol->type != SYMBOL_TYPE) {
            evaluationError("evaluation error: Symbol must be symbol");
        }

        // Verify symbol uniqueness
        Value *current = newframe->bindings;
        while(current->type == CONS_TYPE) {
            Value *localBinding = car(current);
            Value *localSymbol = car(localBinding);

            // If this binding's symbol and our current symbol match
            if(!strcmp(localSymbol->s, symbol->s)) {
                evaluationError("evaluation error: Binding already exists");
            }
            current = cdr(current);
        }

        //push it to the frame 
        Value *result = eval(value, frame);
        Value *newBinding = cons(symbol, result);
        newframe->bindings = cons(newBinding, newframe->bindings);

        bindingsList = cdr(bindingsList);
    }
    //body should have at least one expression
    if (bindingsList->type != NULL_TYPE) {
        evaluationError("evaluation error: No body exist");
    }
    return evalBegin(body, newframe);
}

Value *evalLetStar(Value *args, Frame *frame) {
    // Check for malformed let expression
    if (args->type != CONS_TYPE || cdr(args)->type != CONS_TYPE) {
        evaluationError("evaluation error: must be cons type in let");
    }
    Value *bindingsList = car(args);
    Value *body = cdr(args);

    Frame *newframe = makeFrame(frame);

    while(bindingsList->type == CONS_TYPE) {
        Value *binding = car(bindingsList);

        //binding should be a pair of symbol and value 
        if (binding->type != CONS_TYPE ||
             cdr(binding)->type != CONS_TYPE ||
              cdr(cdr(binding))->type != NULL_TYPE) {
            evaluationError("evaluation error: Binding input not valid");
        }
        
        Value *symbol = car(binding);
        Value *value = car(cdr(binding));
        //symbol should be a symbol
        if (symbol->type != SYMBOL_TYPE) {
            evaluationError("evaluation error: Symbol must be symbol");
        }

        //push it to the frame 
        Value *result = eval(value, newframe);
        Value *newBinding = cons(symbol, result);
        newframe->bindings = cons(newBinding, newframe->bindings);

        bindingsList = cdr(bindingsList);
    }
    //body should have at least one expression
    if (bindingsList->type != NULL_TYPE) {
        evaluationError("evaluation error: No body exist");
    }
    return evalBegin(body, newframe);
}

Value *evalLetRec(Value *args, Frame *frame) {
    // Check for malformed let expression
    if (args->type != CONS_TYPE || cdr(args)->type != CONS_TYPE) {
        evaluationError("evaluation error: must be cons type in let");
    }
    Value *bindingsList = car(args);
    Value *body = cdr(args);
    Frame *newframe = makeFrame(frame);

    while(bindingsList->type == CONS_TYPE) {
        Value *binding = car(bindingsList);

        //binding should be a pair of symbol and value 
        if (binding->type != CONS_TYPE ||
             cdr(binding)->type != CONS_TYPE ||
              cdr(cdr(binding))->type != NULL_TYPE) {
            evaluationError("evaluation error: Binding input not valid");
        }
        
        Value *symbol = car(binding);
        //symbol should be a symbol
        if (symbol->type != SYMBOL_TYPE) {
            evaluationError("evaluation error: Symbol must be symbol");
        }

        //push it to the frame 
        Value *newBinding = cons(symbol, makeNull());
        newframe->bindings = cons(newBinding, newframe->bindings);
        bindingsList = cdr(bindingsList);
    }

    bindingsList = car(args);
    Value *curBinding = newframe->bindings;
    while (bindingsList->type == CONS_TYPE) {
        Value *binding = car(bindingsList);
        Value *value = car(cdr(binding));

        // Replace value on frame
        Value *result = eval(value, newframe);
        car(curBinding)->c.cdr = result;
        bindingsList = cdr(bindingsList);
        curBinding = cdr(curBinding);
    }

    if (bindingsList->type != NULL_TYPE) {
        evaluationError("evaluation error: No body exists");
    }

    return evalBegin(body, newframe);
}

// TODO: Error Checking
Value *evalCond(Value *args, Frame *frame) {
    Value *clauses = args;
    while(clauses->type != NULL_TYPE) {
        Value *currentClause = car(clauses);
        if(car(currentClause)->type == SYMBOL_TYPE && !strcmp(car(currentClause)->s, "else")) {
            return eval(car(cdr(currentClause)), frame);
        }

        Value *results = eval(car(currentClause), frame);

        if(results->type == BOOL_TYPE && results->i == 0) {
            clauses = cdr(clauses);
        } else {
            return eval(car(cdr(currentClause)), frame);
        }

    }
    return makeVoid();
}

// Set! Evaluation
Value *evalSetBANG(Value *args, Frame *frame) {
    // Makes sure we're given 2 args
    if (length(args) != 2) {
        evaluationError("evaluation error: arity mismatch");
    }
    
    //Collects symbol and makes sure its a symbol
    Value *symbol = car(args);
    if (symbol->type != SYMBOL_TYPE) {
        evaluationError("evaluation error: Not a symbol");
    }

    // Collects evaluated result and frame pointer
    Value *result = eval(car(cdr(args)), frame);
    Frame *framePtr = frame;

    // While there are still frames to check
    while(framePtr != NULL) {
        //Collects bindings and runs until there are none left
        Value *curBindings = framePtr->bindings;
        while (curBindings->type == CONS_TYPE) {
            // Gets current bindings
            Value *curBinding = car(curBindings);
            // Checks if current binding symbol matches set!
            if(!strcmp(symbol->s, car(curBinding)->s)) {
                curBinding->c.cdr = result;
                return makeVoid();
            }
            curBindings = cdr(curBindings);
        }
        framePtr = framePtr->parent;
    }

    // Binding not found, can't change what doesn't exist
    evaluationError("evaluation error: cannot set value before definition");
    return makeVoid(); //Stupid
}

Value *evalLoad(Value *args, Frame *frame) {
    // Makes sure there is only 1 file name
    if (args->type != CONS_TYPE || cdr(args)->type != NULL_TYPE) {
        evaluationError("evaluation error: arity mismatch");
    }

    // Makes sure file name is a string
    Value *fileName = car(args);
    if (fileName->type != STR_TYPE) {
        evaluationError("evaluation error: file name must be a string");
    }

    // Opens files and redirects stdin to the new file
    // Allowing the tokenizer function to use this files stdin
    FILE *file = freopen(fileName->s, "r", stdin);
    if (file == NULL) {
        evaluationError("evaluation error: File doesn't exist");
    }

    // Tokenize and parse
    Value *tokens = tokenize();
    Value *tree = parse(tokens);

    // Close the file
    fclose(file);

    // Return the last thing
    return evalBegin(tree, frame);
}

Value *evalQuote(Value *args) {
    if (args->type != CONS_TYPE || cdr(args)->type != NULL_TYPE) {
        evaluationError("evaluation error: quote requires exactly one argument");
    }
    return car(args);
}

// PROJECT 7 WORK ON
Value *primitiveAdd(Value *args) {
    // error checking on args, a list of inputs
    // printf("primitive add called\n");
    if (args->type != CONS_TYPE) {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = 0;
        return result;
    }

    Value *first = args;
    double sum = 0; 
    int seenDouble = 0; // flag to check if we have seen a double, if we have we will return a double instead of an int
    while(first->type != NULL_TYPE){
        Value *arg = car(first);
        if (arg->type == INT_TYPE) {
            sum += arg->i;
        } else if (arg->type == DOUBLE_TYPE) {
            sum += arg->d;
            seenDouble = 1;
        } else {
            // printf("Error: + only accepts numbers\n");
            evaluationError("evaluation error: Numbers only");
        }
        first = cdr(first);
    }

    if (seenDouble) {
        Value *result = makeNull();
        result->type = DOUBLE_TYPE;
        result->d = sum;
        return result;
    } else {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = (int)sum;
        return result;
    }
    // printf("primitive add finished\n");
    // compute the result as a single value
}

Value *primitiveMultiply(Value *args) {
    // error checking on args, a list of inputs
    // printf("primitive add called\n");
    if (args->type != CONS_TYPE) {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = 1;
        return result;
    }

    Value *first = args;
    double product = 1; 
    int seenDouble = 0; // flag to check if we have seen a double, if we have we will return a double instead of an int
    while(first->type != NULL_TYPE){
        Value *arg = car(first);
        if (arg->type == INT_TYPE) {
            product *= arg->i;
        } else if (arg->type == DOUBLE_TYPE) {
            product *= arg->d;
            seenDouble = 1;
        } else {
            // printf("Error: + only accepts numbers\n");
            evaluationError("evaluation error: Numbers only");
        }
        first = cdr(first);
    }

    if (seenDouble) {
        Value *result = makeNull();
        result->type = DOUBLE_TYPE;
        result->d = product;
        return result;
    } else {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = (int)product;
        return result;
    }
    // printf("primitive add finished\n");
    // compute the result as a single value
}

Value *primitiveDivide(Value *args) {
    if (args->type != CONS_TYPE) {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = 1;
        return result;
    }

    Value *first = args;
    Value *arg = car(first);
    double quotient;
    int seenDouble = 0;
    if (arg->type == INT_TYPE) {
        quotient = arg->i;
    } else if (arg->type == DOUBLE_TYPE) {
        quotient = arg->d;
        seenDouble = 1;
    } else {
        evaluationError("evaluation error: Numbers only");
    }
    first = cdr(first);

    while(first->type != NULL_TYPE){
        Value *arg = car(first);
        if (arg->type == INT_TYPE) {
            quotient /= arg->i;
        } else if (arg->type == DOUBLE_TYPE) {
            quotient /= arg->d;
            seenDouble = 1;
        } else {
            evaluationError("evaluation error: Numbers only");
        }
        first = cdr(first);
    }

    if (seenDouble) {
        Value *result = makeNull();
        result->type = DOUBLE_TYPE;
        result->d = quotient;
        return result;
    } else {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = (int)quotient;
        return result;
    }
    // printf("primitive add finished\n");
    // compute the result as a single value
}

Value *primitiveLessThanOrEqualTo(Value *args) {
    // Check if its a cons type
    if (args->type != CONS_TYPE || cdr(args)->type != CONS_TYPE) {
        evaluationError("evaluation error: arity mismatch");
    }

    Value *argsPtr = args;

    while(cdr(argsPtr)->type == CONS_TYPE){
        Value *curFirst = car(argsPtr);
        Value *curSecond = car(cdr(argsPtr));
        double firstVal;
        double secondVal;

        if (curFirst->type == INT_TYPE) {
            firstVal = (double)curFirst->i;
        } else if (curFirst->type == DOUBLE_TYPE) {
            firstVal = curFirst->d;
        } else {
            evaluationError("evaluation error: not a number");
        }

        if (curSecond->type == INT_TYPE) {
            secondVal = (double)curSecond->i;
        } else if (curSecond->type == DOUBLE_TYPE) {
            secondVal = curSecond->d;
        } else {
            evaluationError("evaluation error: not a number");
        }

        if (firstVal > secondVal) {
            return makeFalse();
        } else {
            argsPtr = cdr(argsPtr);
        }
    }

    return makeTrue();
}

Value *primitiveSubtract(Value *args) {
    // error checking on args, a list of inputs
    // printf("primitive add called\n");
    if (args->type != CONS_TYPE) {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = 1;
        return result;
    }

    Value *first = args;
    Value *arg = car(first);
    double sum;
    int seenDouble = 0; // flag to check if we have seen a double, if we have we will return a double instead of an int
    if (arg->type == INT_TYPE) {
        sum = arg->i;
    } else if (arg->type == DOUBLE_TYPE) {
        sum = arg->d;
        seenDouble = 1;
    } else {
        // printf("Error: + only accepts numbers\n");
        evaluationError("evaluation error: Numbers only");
    }
    first = cdr(first);

    while(first->type != NULL_TYPE){
        Value *arg = car(first);
        if (arg->type == INT_TYPE) {
            sum -= arg->i;
        } else if (arg->type == DOUBLE_TYPE) {
            sum -= arg->d;
            seenDouble = 1;
        } else {
            // printf("Error: + only accepts numbers\n");
            evaluationError("evaluation error: Numbers only");
        }
        first = cdr(first);
    }

    if (seenDouble) {
        Value *result = makeNull();
        result->type = DOUBLE_TYPE;
        result->d = sum;
        return result;
    } else {
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = (int)sum;
        return result;
    }
    // printf("primitive add finished\n");
    // compute the result as a single value
}

// Helper function for recursive eq? 
static Value* recEq(Value *a, Value *b) {
    if (a == b) return makeTrue();
    if (a->type != b->type) return makeFalse();
    if (a->type == CONS_TYPE) {
        if (recEq(car(a), car(b))->i == 0) return makeFalse();
        return recEq(cdr(a), cdr(b));
    }
    return makeFalse();
}

//compares items directly iterate throught list actualy looks at items 
Value *primitiveEq(Value *args) {
    if (length(args) != 2){
        evaluationError("evaluation error: Arity mismatch");
    }
    // Check if the types are different, if they are return false
    if (car(args)->type != car(cdr(args))->type) {
        return makeFalse();
    }

    Value *first = car(args);
    Value *second = car(cdr(args));

    switch(first->type) {
        case INT_TYPE:
            return (first->i == second->i) ? makeTrue() : makeFalse();
        case DOUBLE_TYPE:
            return (first->d == second->d) ? makeTrue() : makeFalse();
        case BOOL_TYPE:
            return (first->i == second->i) ? makeTrue() : makeFalse();
        case STR_TYPE:
            return (!strcmp(first->s, second->s)) ? makeTrue() : makeFalse();
        case SYMBOL_TYPE:
            return (!strcmp(first->s, second->s)) ? makeTrue() : makeFalse();
        case CONS_TYPE:
            return recEq(first, second);
        case NULL_TYPE:
            return makeTrue();
        case CLOSURE_TYPE:
            return (first == second) ? makeTrue() : makeFalse();
        case VOID_TYPE:
            return makeFalse();
        default:
            evaluationError("bad");
    }

    return makeFalse(); // Should not reach here
}

//the basic = checks if two numbers are the same dosnt do lists or strings
Value* libraryEqual(Value *args){
    if(length(args) != 2){
        evaluationError("evaluation error: Arity mismatch");
    }

    Value *first = car(args);
    Value *second = car(cdr(args));
    if (first->type != second->type) {
        if(first->type == INT_TYPE && second->type == DOUBLE_TYPE ) {
            return first->i == second->d ? makeTrue() : makeFalse();
        }
        if(first->type == DOUBLE_TYPE && second->type == INT_TYPE ) {
            return first->d == second->i ? makeTrue() : makeFalse();
        }
        return makeFalse();
    }

    switch (first->type) {
        case INT_TYPE:
            return first->i == second->i ? makeTrue() : makeFalse();
        case DOUBLE_TYPE:
            return first->d == second->d ? makeTrue() : makeFalse();
        case BOOL_TYPE:
            return first->i == second->i ? makeTrue() : makeFalse();
        case STR_TYPE:
        case SYMBOL_TYPE:
            return !strcmp(first->s, second->s) ? makeTrue() : makeFalse();
        case NULL_TYPE:
            return makeTrue();
        default:
            return makeFalse();
    }
}

// Helper function for recursive equality comparison
Value *recEqual(Value *a, Value *b) {
    if (a == b) return makeTrue(); // same object
    if (a->type != b->type) return makeFalse();
    
    switch (a->type) {
        case INT_TYPE:
            return a->i == b->i ? makeTrue() : makeFalse();
        case DOUBLE_TYPE:
            return a->d == b->d ? makeTrue() : makeFalse();
        case BOOL_TYPE:
            return a->i == b->i ? makeTrue() : makeFalse();
        case STR_TYPE:
        case SYMBOL_TYPE:
            return !strcmp(a->s, b->s) ? makeTrue() : makeFalse();
        case NULL_TYPE:
            return makeTrue();
        case CONS_TYPE:
            // Recursively check car and cdr
            if (recEqual(car(a), car(b))->i == 0) return makeFalse();
            return recEqual(cdr(a), cdr(b));
        case CLOSURE_TYPE:
            return a == b ? makeTrue() : makeFalse(); // pointer equality for closures
        default:
            return makeFalse();
    }
}

// Equal? checks if the two values are the same value with mem addreses 
Value* libraryEquals(Value *args){
    if(length(args) != 2){
        evaluationError("evaluation error: Arity mismatch");
    }

    Value *first = car(args);
    Value *second = car(cdr(args));
    
    return recEqual(first, second);
}

Value *primitiveIsNull(Value *args){
    if(length(args) != 1) {
    evaluationError("evaluation error: Arity mismatch");
    return makeNull(); 
    }

    Value *arg = car(args);
    if(arg->type == NULL_TYPE) {
        Value *result = makeNull();
        result->type = BOOL_TYPE;
        result->i = 1;
        return result;
    } else {
        Value *result = makeNull();
        result->type = BOOL_TYPE;
        result->i = 0;
        return result;
    }
}

Value *libraryZero(Value *args){
    if(length(args) != 1) {
    evaluationError("evaluation error: Arity mismatch");
    return makeNull(); 
    }

    Value *arg = car(args);
    if(arg->type == INT_TYPE && arg->i == 0) {
        Value *result = makeNull();
        result->type = BOOL_TYPE;
        result->i = 1;
        return result;
    } else if (arg->type == DOUBLE_TYPE && arg->d == 0) {
        Value *result = makeNull();
        result->type = BOOL_TYPE;
        result->i = 1;
        return result;
    } else {
        Value *result = makeNull();
        result->type = BOOL_TYPE;
        result->i = 0;
        return result;
    }
}

Value* primitiveCar(Value *args){
    if(length(args) != 1) {
    evaluationError("evaluation error: Arity mismatch");
    return makeNull(); 
    }

    Value *arg = car(args);
    if (arg->type != CONS_TYPE) {
        evaluationError("evaluation error: car requires a pair");
    } else {
        return car(arg);
    }
    return makeNull();
}

Value* primitiveCdr(Value *args){
    if(length(args) != 1) {
    evaluationError("evaluation error: Arity mismatch");
    return makeNull(); 
    }

    Value *arg = car(args);
    if (arg->type != CONS_TYPE) {
        evaluationError("evaluation error: cdr requires a pair");
    } else {
        return cdr(arg);
    }
    return makeNull();
}

Value* primitiveCons(Value *args){
    if(length(args) == 2){

        Value *first = car(args);
        Value *other = car(cdr(args));
        return cons(first, other);

    }else {
        evaluationError("evaluation error: Arity mismatch");
        return makeNull(); 
    }
}

Value *libraryMod(Value *args) {
    if (length(args) != 2) {
        evaluationError("evaluation error: Arity mismatch");
        return makeNull();
    }

    Value *first = car(args);
    Value *second = car(cdr(args));

    if ((first->type != INT_TYPE && first->type != DOUBLE_TYPE) ||
        (second->type != INT_TYPE && second->type != DOUBLE_TYPE)) {
        evaluationError("evaluation error: mod requires number arguments");
        return makeNull();
    }
    //case 1 no doubles use % 
    if (first->type == INT_TYPE && second->type == INT_TYPE) {
        int a = first->i;
        int b = second->i;
        int r = a % b;
        if (b == 0) {
            evaluationError("evaluation error: division by zero in mod");
            return makeNull();
            
        }
        // Adjustment for negative modulus to match DR.Rackets behavior 
        if (r != 0 && ((r > 0) != (b > 0))) {
            r += b;
        }
        Value *result = makeNull();
        result->type = INT_TYPE;
        result->i = r;
        return result;
    }

    // double maths
    double a = (first->type == INT_TYPE) ? first->i : first->d;
    double b = (second->type == INT_TYPE) ? second->i : second->d;

    if (b == 0) {
        evaluationError("evaluation error: division by zero in mod");
        return makeNull();
    }
    //cant use % with doubles so we have to do it manually, this is the quotient rounded towards zero
    int q = (int)(a / b); 
    if (a < 0 && a != q * b) q--;
    double r = a - q * b;

    Value *result = makeNull();
    result->type = DOUBLE_TYPE;
    result->d = r;
    // Adjustment for negative modulus to match DR.Rackets behavior 
    if (r != 0 && ((r > 0) != (b > 0))) {
        r += b;
    }
    result->d = r;
    return result;
}

//combinds two lists together by making a new one
Value *libraryAppend(Value *args) {
    if (length(args) != 2) {
        evaluationError("evaluation error: Arity mismatch");
        return makeNull();
    }

    Value *first = car(args);
    Value *second = car(cdr(args));

    if (first->type != CONS_TYPE && first->type != NULL_TYPE) {
        evaluationError("evaluation error: append requires list arguments");
        return makeNull();
    }
    if (second->type != CONS_TYPE && second->type != NULL_TYPE) {
        evaluationError("evaluation error: append requires list arguments");
        return makeNull();
    }

    if (first->type == NULL_TYPE) {
        return second;
    }
    if (second->type == NULL_TYPE) {
        return first;
    }

    // We know both are cons at this point, we can safely smoosh
    //make new list 
    Value *result = cons(car(first), makeNull());
    Value *currentResult = result;
    Value *currentFirst = cdr(first);
    //copy front
    while (currentFirst->type != NULL_TYPE) {
        currentResult->c.cdr = cons(car(currentFirst), makeNull());
        currentResult = cdr(currentResult);
        currentFirst = cdr(currentFirst);
    }
    //smoosh them together 
    currentResult->c.cdr = second;

    return result;
}

//makes a list out of the arguments given to it, if there are no arguments it returns empty list
Value *libraryList(Value *args) {
    if (args->type == NULL_TYPE) {
        return makeNull();
    } else {
        return cons(car(args), libraryList(cdr(args)));
    }
}

Value *primitivePair(Value *args) {
    if (args->type != CONS_TYPE || cdr(args)->type != NULL_TYPE) {
        evaluationError("evaluation error: Arity mismatch");
    }

    if (car(args)->type == CONS_TYPE) {
        return makeTrue();
    } else {
        return makeFalse();
    }
}

// Takes in a closure and evals a set of arguments base on the closures body
Value *apply(Value *function, Value *args) {
    //Will change in next checkpoint
    if (function->type == PRIMITIVE_TYPE) {
        // printf("applying primitive function\n");
        return (function->pf)(args);
    }
    // printf("apply called\n");
    if (function->type != CLOSURE_TYPE) {
        evaluationError("evaluation error: Must be a closure");
    }
    Frame *functionFrame = function->cl.parent;
    Frame *newFrame = makeFrame(functionFrame);
    Value *symbols = function->cl.args;
    Value *body = function->cl.body;

    bindToFrame(symbols, args, newFrame);

    Value *result = eval(body, newFrame);
    return result;

    // printf("apply finished\n");
}

Value *primitiveApply(Value *args) {
    if (args->type != CONS_TYPE || cdr(args)->type != CONS_TYPE || cdr(cdr(args))->type != NULL_TYPE) {
        evaluationError("evaluation error: arity mismatch");
    }

    return apply(car(args), (car(cdr(args))));
}

// basic printValue function that can print any type of value
void printValue(Value *value) {
    switch (value->type) {
        case INT_TYPE:
            printf("%d", value->i);
            break;
        case DOUBLE_TYPE:
            if (value->d == (double)(int)value->d) {
                printf("%.1f", value->d);
            } else {
                printf("%g", value->d);
            }
            break;
        case BOOL_TYPE:
            printf("%s", (value->i == 1) ? "#t" : "#f");
            break;
        case STR_TYPE:
            printf("\"%s\"", value->s);
            break;
        case SYMBOL_TYPE:
            printf("%s", value->s);
            break;
        case CONS_TYPE:
            printf("(");
            printTree(value);
            printf(")");
            break;
        case NULL_TYPE:
            printf("()");
            break;
        case CLOSURE_TYPE:
        case VOID_TYPE: //dont print
            break;
        default:
            printf("printValue error: invalid type\n");
            texit(1);
    }
}

//PROJECT 7 TODO
void bind(char *name, Value *(*function)(Value *), Frame *frame) {
    // printf("binding %s\n", name);
    Value *symbol = makeNull();
    symbol->type = SYMBOL_TYPE;
    symbol->s = name; 
    Value *value = makeNull();
    value->type = PRIMITIVE_TYPE;
    value->pf = function;
    frame->bindings = cons(cons(symbol, value), frame->bindings);
    // printf("binding %s done\n", name);
}

// Main interpret function that evaluates a tree of expressions and prints the result of each expression
void interpret(Value *tree) {
    Frame *globalFrame = talloc(sizeof(Frame));
    globalFrame->parent = NULL;
    globalFrame->bindings = makeNull();
    // printf("Initializing global frame\n");
    // bind("quote", evalQuote, globalFrame); // Sean put this here define was breaking on lists for quote look up
    // bind("'", evalQuote, globalFrame);
    bind("+", primitiveAdd, globalFrame);
    bind("*", primitiveMultiply, globalFrame);
    bind("/", primitiveDivide, globalFrame);
    bind("-", primitiveSubtract, globalFrame);
    bind("null?", primitiveIsNull, globalFrame);
    bind("car", primitiveCar, globalFrame);
    bind("cdr", primitiveCdr, globalFrame);
    bind("cons", primitiveCons, globalFrame);
    bind("zero?", libraryZero, globalFrame);   
    bind("=", libraryEqual, globalFrame);
    bind("eq?", primitiveEq, globalFrame);
    bind("equal?", libraryEquals, globalFrame);
    bind("modulo", libraryMod, globalFrame);
    bind("append", libraryAppend, globalFrame);
    bind("list", libraryList, globalFrame);
    bind("<=", primitiveLessThanOrEqualTo, globalFrame);
    bind("apply", primitiveApply, globalFrame);
    bind("pair?", primitivePair, globalFrame);

    // printf("Global frame initialized\n");
    //Continued
    
    Value *result = makeNull();

    while (tree->type == CONS_TYPE) { //eval top level expressions

        result = eval(car(tree), globalFrame);
        tree = cdr(tree);

        printValue(result);
        if (result->type != VOID_TYPE) { // only print a new line if the result is not empty
            printf("\n");
        }
    }
    tfree();
}

// Evaluates an expression based on the type of the expression and returns the result
Value *eval(Value *expr, Frame *frame) {
    assert(expr != NULL && "Error (eval): null pointer");

    switch (expr->type) {
        case INT_TYPE:
        case DOUBLE_TYPE:
        case BOOL_TYPE:
        case STR_TYPE:
            return expr;
        case SYMBOL_TYPE:
            return lookUpSymbol(expr, frame); 
        case CONS_TYPE: {
            Value *first = car(expr);
            Value *args = cdr(expr);
            if (first->type == SYMBOL_TYPE) {
                if (!strcmp(first->s, "if")) {
                    return evalIf(args, frame);
                }else if (!strcmp(first->s, "quote") || !strcmp(first->s, "\'")) {
                    return evalQuote(args);
                }else if (!strcmp(first->s, "let")) {
                   return evalLet(args, frame);
                }else if (!strcmp(first->s, "let*")) {
                    return evalLetStar(args, frame);
                }else if (!strcmp(first->s, "letrec")) {
                    return evalLetRec(args, frame);
                }else if(!strcmp(first->s, "lambda")) {
                    return lambda(args, frame);
                } else if(!strcmp(first->s, "define")) {
                    return define(args, frame);
                } else if(!strcmp(first->s, "cond")) {
                    return evalCond(args, frame);
                } else if(!strcmp(first->s, "set!")) {
                    return evalSetBANG(args, frame);
                } else if(!strcmp(first->s, "begin")) {
                    return evalBegin(args, frame);
                } else if(!strcmp(first->s, "load")) {
                    return evalLoad(args, frame);
                }
            }

            // 1. Eval all args
            // 2. call apply
            Value *evaledFirst = eval(first, frame);
            Value *evaledArgs = evalArgs(args, frame);

            Value *applied = apply(evaledFirst, evaledArgs);

            return applied;
            break;
        }
        case CLOSURE_TYPE:
            return expr;
        default:
            //cons and null should not be directly evaluated
            evaluationError("evaluation error: cons and null cannot be evaluated");
            break;
    }
    return NULL;
}
