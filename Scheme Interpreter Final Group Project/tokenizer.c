#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "value.h"
#include <assert.h>
#include "talloc.h"
#include "tokenizer.h"
#include "linkedlist.h"
#include "vector.h"

// Copies the first `index` chars out of the vector into a fresh
// null-terminated C string that lives in talloc-managed memory
char* save(Vector *vector, int index){
    char *tokenVal = talloc(sizeof(char) * (index + 1)); // +1 for '\0'
    for(int i = 0 ; i < index ; i++){
        get(vector, i, &tokenVal[i]);
    }
    tokenVal[index] = '\0';
    return tokenVal;
}

// Saves String values
char* saveStr(Vector *vector, int index){
    char *tokenVal = talloc(sizeof(char) * (index)); // +1 for '\0'
    for(int i = 1 ; i < index ; i++){
        get(vector, i, &tokenVal[i - 1]);
    }
    tokenVal[index-1] = '\0';
    return tokenVal;
}

// Saves Integer values
int saveInt(Vector *vector, int index) {
    char *tokenVal = talloc(sizeof(char) * (index + 1)); // +1 for '\0'
    for(int i = 0 ; i < index ; i++){
        get(vector, i, &tokenVal[i]);
    }
    tokenVal[index] = '\0';
    return atoi(tokenVal);
}

// Saves Double values
double saveDoub(Vector *vector, int index) {
    char *tokenVal = talloc(sizeof(char) * (index + 1)); // +1 for '\0'
    for(int i = 0 ; i < index ; i++){
        get(vector, i, &tokenVal[i]);
    }
    tokenVal[index] = '\0';
    return atof(tokenVal);
}

// Saves Boolean values
int saveBool(Vector *vector, int index) {
    char val;
    get(vector, 1, &val);
    if (val == 't' || val == 'T') {
        return 1;
    }
    else {
        return 0;
    }
}

// Characters that mark the end of a token. EOF counts too so that end-of-input cleanly 
// terminates whatever token we were building
bool isDelimeter(int character) {
    if(character == '(' || character == ')' || character == ' ' || character == ';' || character == '\"' || character == '\n' || character == '\t' || character == EOF) {
        return true;
    }
    else {
        return false;
    }
}

// Checks if the character passed in is a digit
bool isDigit(char character) {
    if(character >= '0' && character <= '9') {
        return true;
    } else {
        return false;
    }
}

// Checks if the character passed in is a letter
bool isLetter(char character) {
    if ((character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z')) {
        return true;
    } else {
        return false;
    }
}

// Legal first character of a symbol 
bool isInitial(char character) {
    if (isLetter(character) || character == '!' || character == '$' || character == '%' || character == '&' 
        || character == '*' || character == '/' || character == ':' || character == '<' || character == '='
        || character == '>' || character == '?' || character == '~' || character == '_' || character == '^') {
            return true;
    } else {
        return false;
    }
}

// Legal non-first character of a symbol 
bool isSubsequent(char character) {
    if (isInitial(character) || isDigit(character) || character == '.' || character == '+' || character == '-') {
        return true;
    }
    else {
        return false;
    }
}

// Reads a symbol token. Caller has already placed *charRead in the vector;
// we keep reading subsequent chars, stop at the first non-subsequent, and push that terminator 
// back so the main loop can re-tokenize it
void isIdentifier(int *charRead, Value **list, Value *newVal, Vector *vector, int index) {
    if (isInitial(*charRead)) {
        *charRead = fgetc(stdin);
        while (isSubsequent(*charRead)) {
            add(vector, index++, *charRead);
            *charRead = fgetc(stdin);
        }
        ungetc(*charRead, stdin);
        newVal->type = SYMBOL_TYPE;
        newVal->s = save(vector, index);
        *list = cons(newVal, *list);
    } else if (!isDelimeter(*charRead)) {
        printf("Syntax error: '%c' created an invalid identifer\n", *charRead);
        destroy(vector);
        texit(1);
    }
}

// Handles numbers with a leading decimal
void leadingDec(int *charRead, Value **list, Value *newVal, Vector *vector, int index) {
    *charRead = fgetc(stdin);
    if (!isDigit(*charRead)) {
        printf("Syntax error: Leading decimal must be followed by a digit\n");
        destroy(vector);
        texit(1);
    }
    while (isDigit(*charRead)) {
        add(vector, index++, *charRead);
        *charRead = fgetc(stdin);
    }
    if (!isDelimeter(*charRead)) {
        printf("Syntax error: '%c' created an invalid number\n", *charRead);
        destroy(vector);
        texit(1);
    }
    ungetc(*charRead, stdin);
    newVal->type = DOUBLE_TYPE;
    newVal->d = saveDoub(vector, index);
    *list = cons(newVal, *list);
}

// Handles Strings
void strToken(int *charRead, Value **list, Value *newVal, Vector *vector, int index) {
    *charRead = fgetc(stdin);
    while (*charRead != '\"' && *charRead != EOF) {
        // Backslash escape: peek the next char and make sure it's one
        // we support (\n \t \\ \' \"), the pair is stored verbatim
        if (*charRead == '\\') {
            *charRead = fgetc(stdin);
            switch (*charRead) {
                case 'n':  *charRead = '\n'; break;
                case 't':  *charRead = '\t'; break;
                case '\\': *charRead = '\\'; break;
                case '\'': *charRead = '\'';  break;
                case '"':  *charRead = '"';  break;
                default:
                    printf("Syntax error: \\%c is not valid\n", *charRead);
                    destroy(vector);
                    texit(1);
            }
        }
        add(vector, index++, *charRead);
        *charRead = fgetc(stdin);
    }
    // Hit EOF before the closing quote, unterminated string
    if (*charRead == EOF) {
        printf("Syntax error: file ended before string was closed\n");
        destroy(vector);
        texit(1);
    }
    // Closing quote is part of the stored token
    newVal->type = STR_TYPE;
    newVal->s = saveStr(vector, index);
    *list = cons(newVal, *list);
}

// Reads an integer or double. Assumes the first digit is already in the
// vector (caller added it). Ends by un getting the trailing delimiter so the main loop picks it 
// up as its own token
void numberToken(int *charRead, Value **list, Value *newVal, Vector *vector, int index) {
    // Only adds digits after the first peek ahead, add if still a digit
    while(isDigit(*charRead)) {
        *charRead = fgetc(stdin);
        if(isDigit(*charRead)){
            add(vector, index++, *charRead);
        }
    }
    // Hit a delimiter right after the digits plain integer
    if(isDelimeter(*charRead)) {
        newVal->type = INT_TYPE;
        newVal->i = saveInt(vector, index);
        *list = cons(newVal, *list);
        ungetc(*charRead, stdin);
    } else if (*charRead == '.') {
        // Decimal point: add it, then consume any fractional digits
        add(vector, index++, *charRead);
        *charRead = fgetc(stdin);
        while(isDigit(*charRead)) {
            add(vector, index++, *charRead);
            *charRead = fgetc(stdin);
        }
        if(isDelimeter(*charRead)) {
            newVal->type = DOUBLE_TYPE;
            newVal->d = saveDoub(vector, index);
            *list = cons(newVal, *list);
            ungetc(*charRead, stdin);
        } else {
            // Something like 3.5x or 3.5.5, not a well-formed number
            printf("Syntax error: '%c' created an invalid number\n", *charRead);
            destroy(vector);
            texit(1);
        }
    } else {
        // Something like 4x, digit run ended on a non-delimiter, non-dot
        printf("Syntax error: '%c' created an invalid number\n", *charRead);
        destroy(vector);
        texit(1);
    }
}

// Handles numbers starting with a + or a -
void plusMinus(int *charRead, Value **list, Value *newVal, Vector *vector, int index) {
    *charRead = fgetc(stdin);
    if(isDelimeter(*charRead)) {
        newVal->type = SYMBOL_TYPE;
        newVal->s = save(vector, index);
        *list = cons(newVal, *list);
        ungetc(*charRead, stdin); // preserve the delimiter
    }
    else if (isDigit(*charRead)) {
        add(vector, index++, *charRead);
        numberToken(charRead, list, newVal, vector, index);
    } else if (*charRead == '.') {
        numberToken(charRead, list, newVal, vector, index);
    } else {
        printf("Syntax error: '%c' created an invalid number\n", *charRead);
        destroy(vector);
        texit(1);
    }
}

//Handles Booleans
void boolToken(int *charRead, Value **list, Value *newVal, Vector *vector, int index) {
    *charRead = fgetc(stdin);
    add(vector, index++, *charRead);
    if(*charRead == 't' || *charRead == 'T' || *charRead == 'f' || *charRead == 'F' ) {
    *charRead = fgetc(stdin);
    if(isDelimeter(*charRead)) {
        ungetc(*charRead, stdin);
        newVal->type = BOOL_TYPE;
        newVal->i = saveBool(vector, index);
        *list = cons(newVal, *list);
    } else {
        printf("Syntax error: '%c' created an invalid bool\n", *charRead);
        destroy(vector);
        texit(1);
    }
    } else {
        printf("Syntax error: '%c' created an invalid bool\n", *charRead);
        destroy(vector);
        texit(1);
    }
}

// Walks the token list and prints each token alongside its type
void displayTokens(Value *list) {
    Value *curList = list;

    assert(list != NULL);
    assert(list->type == CONS_TYPE || list->type == NULL_TYPE);

    while (curList->type != NULL_TYPE) {
        Value *curItem = car(curList);

        switch (curItem->type) {
            case INT_TYPE:
                printf("%d:integer\n", curItem->i);
                break;
            case DOUBLE_TYPE:
                printf("%g:double\n", curItem->d);
                break;
            case STR_TYPE:
                printf("\"%s\":string\n", curItem->s);
                break;
            case OPEN_TYPE:
                printf("(:open\n");
                break;
            case CLOSE_TYPE:
                printf("):close\n");
                break;
            case BOOL_TYPE:
                printf("%s:boolean\n", curItem->i ? "#t" : "#f");
                break;
            case SYMBOL_TYPE:
                printf("%s:symbol\n", curItem->s);
                break;
            default:
                printf("Unknown token type \n");
                break;
            }
    curList = cdr(curList);
    }
}

// Reads characters from stdin and returns a linked list of tokens in the
// order they appeared, exits via texit on malformed input
Value *tokenize() {
    int charRead;
    char *value;
    int index = 0;
    Value *list = makeNull();
    Value *newVal;
    Vector *vector = talloc(sizeof(Vector));
    init(vector, 10);
    charRead = fgetc(stdin);
    add(vector, index++, charRead);
    // Invariant: charRead holds the current char and vector[0] already has it
    while (charRead != EOF) {
        newVal = talloc(sizeof(Value));
        if (charRead == '#') { //Bool
            boolToken(&charRead, &list, newVal, vector, index);
        } else if (charRead == '(') { //Open paren
            newVal->type = OPEN_TYPE;
            list = cons(newVal, list);
        } else if (charRead == ')') { //Close paren
            newVal->type = CLOSE_TYPE;
            list = cons(newVal, list);
        } else if (isDigit(charRead)) { //Number 
            numberToken(&charRead, &list, newVal, vector, index);
        } else if (charRead == '+' || charRead == '-') {
            plusMinus(&charRead, &list, newVal, vector, index);
        } else if (charRead == ';') { //Comment
            // Skip everything up to the next newline, comments aren't tokens
            while (charRead != '\n' && charRead != EOF) {
                charRead = fgetc(stdin);
            }
        } else if (charRead == '\"') { //String
            strToken(&charRead, &list, newVal, vector, index);
        } else if (charRead == '.') { //Leading decimal 
            leadingDec(&charRead, &list, newVal, vector, index);
        } else if (charRead == '\'') {//single quote for quote function
            newVal->type = SYMBOL_TYPE;
            newVal->s = save(vector, index);
            list = cons(newVal, list);
        }
        else { //symbol
            isIdentifier(&charRead, &list, newVal, vector, index);
        }
        // Done with this token
        // Wipe the buffer and read the first char of the next one so the invariant 
        // holds at the top of the next iteration
        destroy(vector);
        init(vector, 10);
        index = 0;
        charRead = fgetc(stdin);
        add(vector, index++, charRead);
    }
    // Destroy vectory before returning to prevent memory leaks
    destroy(vector);
    // Tokens were consed onto the head, so the list is in reverse read order
    return reverse(list);
}
