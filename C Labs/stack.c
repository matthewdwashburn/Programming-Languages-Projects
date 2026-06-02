#include <stdio.h>

// Pass in the address of a variable in main stack frame to child stack frame
// declare a local variable in the child's stack frame. Then compare the two
// addresses to see which direction the stack allocation grows.
void child_class(int *parentVar) {
    int childVar;

    printf("Variable address in main class stack frame: %p\n", (void *)&parentVar);
    printf("Variable address in child class stack frame: %p\n", (void *)childVar);

    if(&childVar > parentVar) {
        printf("Stack grows up toward higher addresses\n");
    } else {
        printf("Stack grows down toward lower addresses\n");
    }
}

int main(void) {

    // We don't compare two variables in main because the compiler
    // arranges local variables in any order within a single frame so we would
    // not be able to see the true direction the stack grows. Instead we have to
    // pass mainVars address to the child function and compare its address
    // against the variable in the child frame.

    int mainVar;
    child_class(&mainVar);
}