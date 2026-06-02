#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "value.h"
#include <assert.h>
#include "talloc.h"


/*
 * Get the car value of a given list.
 * (Uses assertions to ensure that this is a legitimate operation.)
 */
Value *car(Value *list){
   assert(list != NULL);
   assert(list->type == CONS_TYPE);
   return list->c.car;
}

/*
 * Get the cdr value of a given list.
 * (Uses assertions to ensure that this is a legitimate operation.)
 */
Value *cdr(Value *list){
   assert(list != NULL);
   assert(list->type == CONS_TYPE);
   return list->c.cdr;
}

/*
 * Create an empty list (a new Value object of type NULL_TYPE).
 */
Value *makeNull() {
   Value *nullList = talloc(sizeof(Value));
   if (nullList == NULL) {
      texit(1);
   }
   nullList->type = NULL_TYPE;
   return nullList;
}

/*
 * Create a nonempty list (a new Value object of type CONS_TYPE).
 */
Value *cons(Value *car, Value *cdr) {
   Value *newList = talloc(sizeof(Value));
   if (newList == NULL) {
      texit(1);
   }
   newList->type = CONS_TYPE;
   newList->c.car = car;
   newList->c.cdr = cdr;
   return newList;
}

/*
 * Print a representation of the contents of a linked list.
 */
void display(Value *list) {
   // Verify list is not null and is either cons type or null type
   assert(list->type == CONS_TYPE || list->type == NULL_TYPE);
   Value *curList = list;
   assert(list != NULL);

   while (curList->type != NULL_TYPE) {
      Value *curItem = car(curList);

      switch (curItem->type) { // changed from curList to curItem
         case INT_TYPE:
            printf("%d ", curItem->i);
            break;
         case DOUBLE_TYPE:
            printf("%f ", curItem->d);
            break;
         default :
            printf("%s ", curItem->s);
            break;
      }
      curList = cdr(curList);
   }
   printf("\n");  
}


/*
 * Test if the given value is a NULL_TYPE value.
 * (Uses assertions to ensure that this is a legitimate operation.)
 */
bool isNull(Value *value){
   assert(value != NULL);
   
   return value->type == NULL_TYPE; //if the value is of type NULL_TYPE, then it is an empty list, so we return true. Otherwise, we return false.
   //or we could check directly with somthing like value->value = NULL as long as our types are working fine we should be ok
}

/*
 * Compute the length of the given list.
 * (Uses assertions to ensure that this is a legitimate operation.)
 */
int length(Value *value){
   assert(value != NULL);
   assert(value->type == CONS_TYPE || value->type == NULL_TYPE); //we should only have these two types with cdr

   //initialize our length variable and a pointer to keep track of where we are in the list
   int length = 0;
   Value *curList = value;

   // keep recursing untill we hit a NULL_TYPE value, which is the end of the list
   while (curList->type != NULL_TYPE) {
      assert(curList->type == CONS_TYPE); //if we haven't hit the end of the list
      length++;
      curList = cdr(curList);
      assert(curList != NULL); //we should never have a null pointer in our list
   }
   return length;
}

/*
 * Create a new linked list whose entries correspond to the given list's
 * entries, but in reverse order. The resulting list has new CONS_TYPE nodes,
 * but the stored data is not duplicated; the new list points to the same
 * data Values as the original list.
 *
 * (Uses assertions to ensure that this is a legitimate operation.)
 *
 * FAQ: What if there are nested lists inside that list?
 * ANS: There won't be for this assignment. There will be later, but that will
 *      be after we've got an easier way of managing memory.
 */
Value *reverse(Value *list){
   assert(list != NULL);
   assert(list->type == CONS_TYPE || list->type == NULL_TYPE); //we should only have these two types with cdr

   Value *reversedList = makeNull(); //start with an empty list
   Value *curList = list; //pointer to current cons cell to keep track of where we are in the original list

   while (curList->type != NULL_TYPE) {
      assert(curList->type == CONS_TYPE); //if we haven't hit the end of the list
      Value *curVal = car(curList); //grabs the next value to reverse


      reversedList = cons(curVal, reversedList); // Adds current value and cons it to reversed list 
      curList = cdr(curList); //move to the next item in the original list
      assert(curList != NULL); //we should never have a null pointer in our list
   }
   return reversedList;
}
