// Author: Matthew Washburn 
// Description: An implementation of a dynamic array vector in C that supports
// insertion, deletion, and retrieval with automatic resizing.

#include "vector.h"
#include <stdlib.h>
#include <stdio.h> 

/*
 * Given a pointer to an existent (but uninitialized) Vector, allocates the
 * internal values of the Vector to initialize it to be empty.  The initial
 * size of the internally stored array is the given capacity.
 *
 * Returns 0 for success and 1 for failure.
 */
int init(Vector *list, int initialCapacity) {

   // Access the struct data and allocate the space for the array
   list->data = (int *) malloc(sizeof(int) * initialCapacity);

   // If it fails
   if(list->data == NULL) {
      return 1;
   }

   // The inital capacity of the array
   list->capacity = initialCapacity;

   // How many data items are stored in the array
   list->size = 0;

   // Success
   return 0;
}

/*
 * Given a pointer to an initialized Vector, frees the internal data array of
 * the Vector.
 */
void destroy(Vector *list) {
   // Free the internal array memory
   free(list->data);
   // Set it to null to make sure it throws errors
   list->data = NULL;
}

/*
 * Prints the contents of the Vector.
 */
void print(Vector *list) {
for (int i = 0; i < list->size; i++) {
   printf("%d ", list->data[i]);
}
printf("\n");
}

/*
 * Gets the value stored at the given index inside the given Vector.
 *
 * The value itself is returned through the parameter value.
 *
 * Returns 0 for success and 1 for failure (index too small or too large).
 */
int get(Vector *list, int index, int *value) {
   // If the index is out of bounds
   if(index < 0 || index >= list->size) {
      return 1;
   }
   // Set value at address of value to indexed data
   *value = list->data[index];

   // Success
   return 0;
}

/*
 * Sets the value stored at the given index inside the given Vector.
 *
 * Returns 0 for success and 1 for failure (index too small or too large).
 */
int set(Vector *list, int index, int value) {
   // If the index is out of bounds
   if(index < 0 || index >= list->size) {
      return 1;
   }
   // Set value at address of array index to value
   list->data[index] = value;

   // Success
   return 0;
}

/*
 * Inserts the given value at the given index inside the given Vector.
 *
 * If the list has items in positions 0 through n-1, a new value is permitted
 * to be added at locations 0 through n.  (This is identical to Java's
 * ArrayList behaviour.)  This shifts the current value at the index (if any)
 * and all subsequent values (if any) to the right to make room for the new
 * value.  Inserting at the very end (position equal to size) is fine.  All
 * inserts should increase size by 1.
 *
 * If the internal array is too small to fit a new value, a new array of twice
 * the size is created with malloc.  The values are copied, the Vector is
 * appropriately updated, and the old array is freed.  (Do not use realloc.)
 *
 * Returns 0 for success and 1 for failure (index too small or too large or
 * insufficient memory).
 */
int add(Vector *list, int index, int value) {
   // If the index is out of bounds
   if(index < 0 || index > list->size) {
      return 1;
   }

   // Internal array is full, no new values can be added
   if(list->size == list->capacity) {
      // Create new array twice the size
      int *newArray = (int *) malloc(sizeof(int) * list->capacity * 2);

      // If new array creation fails
      if(newArray == NULL) {
         return 1;  
      }
      
      // Copy over the data
      for(int i = 0; i < list->size; i++) {
         newArray[i] = list->data[i];
      }
      
      // Free the old array memory
      free(list->data);

      // Put the new array in memory
      list->data = newArray;

      // Set new capacity
      list->capacity *= 2;
   }

   // Everything to the right needs to be shifted
   for(int i = list->size - 1; i >= index; i--) {
      list->data[i+1] = list->data[i];
   }
   // Now that everything has been copied one index over, you can overwrite this cell
   list->data[index] = value;

   // Add one to number of data items stored
   list->size++;

   // Success
   return 0;
   }

/*
 * Removes the element at the given index inside the given Vector.
 *
 * Shifts any subsequent values to the left to fill the gap.
 *
 * Returns 0 for success and 1 for failure.
 */
int delete(Vector *list, int index) {
   // If the index is out of bounds
   if(index < 0 || index >= list->size) {
      return 1;
   }

   // Delete item at index
   for(int i = index; i < list->size - 1; i++) {
      list->data[i] = list->data[i + 1];
   }

   // Decrease size
   list->size--;

   // Success
   return 0;
 }
