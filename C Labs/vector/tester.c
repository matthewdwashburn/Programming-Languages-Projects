/*
 * Originally by Dave Musicant, and modified by David Liben-Nowell, Laura
 * Effinger-Dean, and Jed Yang.  Last modified by JY (Fall 2017).
 *
 * Tester program for vectors.
 */

#include <stdio.h>
#include <stdlib.h>
#include "vector.h"

int main(void) {
   Vector *vector = malloc(sizeof(Vector));

   /*
    * Create an empty Vector with a 10-slot capacity, print it, insert 50
    * numbers into it, and print it again.  (This should cause a few rounds of
    * capacity-doubling.)  Then clean up.
    */
   init(vector, 10);
   print(vector);
   for (int i = 0; i < 50; i++) {
      add(vector, 0, i);
   }
   print(vector);
   for (int i = 0; i < 50; i++) {
      int value;
      int status = get(vector, i, &value);
      printf("status = %i, value = %i\n", status, value);
   }
   destroy(vector);

   // Create a new 3-slot Vector; add 20 elements; print.
   init(vector, 3);
   for (int i = 0; i < 20; i++) {
      add(vector, i, i);
   }
   print(vector);

   // Delete a few values; print.
   delete(vector, 6);
   delete(vector, 12);
   delete(vector, 49);
   print(vector);

   // Clean up.
   destroy(vector);
   free(vector);

   return 0;
}
