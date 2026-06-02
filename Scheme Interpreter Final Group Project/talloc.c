#include <stdio.h>
#include <stdlib.h>
#include "value.h"
#include <assert.h>
#include "talloc.h"

static Value *list = NULL; // Global tracked allocation list

/*
 * Create an empty list (a new Value object of type NULL_TYPE).
 */
Value *makeTNull() {
   Value *nullList = malloc(sizeof(Value));
   if (nullList == NULL) {
      texit(1); // malloc failed 
   }   
   nullList->type = NULL_TYPE;
   return nullList;
}

/*
 * Create a nonempty list (a new Value object of type CONS_TYPE).
 */
Value *consT(Value *car, Value *cdr) {
   Value *newList = malloc(sizeof(Value));
   if (newList == NULL) {
      texit(1); // malloc failed 
   }
   newList->type = CONS_TYPE;
   newList->c.car = car;
   newList->c.cdr = cdr;
   return newList;   
}

/*
 * Allocates memory and adds it to the tracked memory array
 */
void *talloc(size_t size){
   void *newMalloc = malloc(size);
   if (newMalloc == NULL) {
      texit(1); // Malloc failed 
   }
   if (list == NULL) {
      list = makeTNull(); // Create nullList if it doesn't yet exist
   }
   list = consT(newMalloc, list); //Attach new memory pointer to array
   return newMalloc;
}

/*
 * Frees tracked allocation array
 */
void tfree(){

   // Handle list null gracefully
   if (list == NULL) {
      return;
   }
   
   Value *curList = list; //pointer to keep track of where we are in the list
   while (curList->type != NULL_TYPE) {
      Value *nextList = curList->c.cdr; //keep track of the next item before we free the current one
      free(curList->c.car); // free the car Value struct
      free(curList); //free the cons cell
      curList = nextList; //move to next
   }
   free(curList); // Free the null type node
   list = NULL; // Reset list to null
}

/*
 * Frees tracked allocation array and exits the program
 */
void texit(int status){                                                                                                                                              
   tfree();                                                                                                                                                         
   exit(status);                                                                                                                                                    
}     
