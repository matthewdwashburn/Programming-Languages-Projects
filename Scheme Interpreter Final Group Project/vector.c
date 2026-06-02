/*
 * Trey Durbin
 * This program mimics an ArrayList data structure using a struct
 */

/* you may want/need to include other things here, e.g., for IO. */
#include "vector.h"
#include <stdlib.h>
#include <stdio.h>
#include "talloc.h"

/*
 * Given a pointer to an existent (but uninitialized) Vector, allocates the
 * internal values of the Vector to initialize it to be empty.  The initial
 * size of the internally stored array is the given capacity.
 *
 * Returns 0 for success and 1 for failure.
 */
int init(Vector *list, int initialCapacity) {
   list->data = malloc(initialCapacity * sizeof(char));
   if (list->data == NULL) {
      return 1;
   }

   list->capacity = initialCapacity;
   list->size = 0;
   return 0;
}

/*
 * ... and your other functions go here.  See vector.h for the list of
 * functions that you must implement.
 */

/*
 * Function that takes in a vector and destroys it's contents
 */
void destroy(Vector *list) {
   free(list->data);
   list->size = 0;
}

/*
 * Function that takes in a vector and prints it's contents
 */
void print(Vector *list) {
   char *point = list->data;
   for (int i = 0; i < list->size; i++) {
      printf("%c ", *point);
      point++;
   }
}

/*
 * A function that takes in a vector, index, and pointer to a value
 * that stores the value at that index in the pointer
 * returns 1 if fails, 0 if succeeds
 */
int get(Vector *list, int index, char *value) {
   if (((index + 1) > list->size) || (index < 0)) {
      return 1;
   }

   *value = list->data[index];
   return 0;    
}

/*
 * Function that takes in a vector, index, and value
 * And sets the value at that index to a new value
 * Returns 1 for failure, 0 for success
 */
int set(Vector *list, int index, char value) {
   if (((index + 1) > list->size) || (index < 0)) {
      return 1;
   }

   list->data[index] = value;
   return 0;
}

/*
 * Function that takes in a vector and doubles it's size
 * returns 1 for failure 0 for success
 */
int doubleArray(Vector *list) {
   char *temp = malloc((list->capacity * 2) * sizeof(int));
   if (temp == NULL) {
      return 1;
   }

   char *point = list->data;
   char *pointTemp = temp;
   for (int i = 0; i < list->size; i++) {
      *pointTemp = *point;
      pointTemp++;
      point++;
   }

   free(list->data);

   list->data = temp;
   list->capacity = list->capacity * 2;

   return 0; 
}

/*
 * Function that takes in a vector, index, and value
 * and adds the value to that index
 * returns 1 for failure, 0 for success
 */
int add(Vector *list, int index, char value) {
   if ((index > list->size) || (index < 0)) {
      return 1;
   }

   if ((list->size + 1) > list->capacity) {
      int doub = doubleArray(list);
      if (doub == 1) {
         return 1;
      } 
   }

   list->size += 1;
   int i;
   for (i = (list->size - 1); i > index; i--) {
      list->data[i] = list->data[i-1];
   }

   list->data[i] = value;
   return 0;
}

/*
 * Function that takes in a vector and an index
 * and removes the item at that index
 * returns 1 for failure 0 for success
 */
int delete(Vector *list, int index) {
   if (((index + 1) > list->size) || (index < 0)) {
      return 1;
   }

   for (int i = index; i < (list->size - 1); i++) {
      list->data[i] = list->data[i+1];
   }

   list->size -= 1;
   return 0;   
}
