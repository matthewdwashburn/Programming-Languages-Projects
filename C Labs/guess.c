#include <stdlib.h>
#include <time.h>
#include <stdio.h> 


int main(void) {
// Seed random
srand(time(NULL));

// Random int in range
int max = 100;
int min = 0;
int randomInt = rand() % (max - min + 1) + min;
    // Enter
int guess;
printf("Guess a number: ");
while(1) {
    int result = scanf("%d", &guess);
    if(result != 1) {
        printf("Error: Invalid input. Please enter a number.\n");
    } else {
        if(guess == randomInt) {
            printf("Correct! The answer was %d.\n", randomInt);
            break;
        } else if(guess < randomInt) {
            printf("Too low! Guess again: ");
        } else if(guess > randomInt) {
            printf("Too high! Guess again: ");
        }
    }
}
}



