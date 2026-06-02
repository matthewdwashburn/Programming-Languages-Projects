/* A program for converting temperature from Fahrenheit to Celcius */

#include <stdio.h> 

int main(void) {
    float f;
    printf("What is the temperature in degrees Fahrenheit?\n");

    /* scanf returns the number of items read */
    int result = scanf("%f", &f);

    /* so if result is not run, we know scanf failed to read input*/
    if(result != 1) {
        printf("Error: Invalid input. Please enter a number.\n");
    } else {
        float c;

    c = (5.0 * (f - 32.0)) / 9.0;

    printf("%f degrees Fahrenheit is %f degrees Celsius.\n", f, c);
    }
}
