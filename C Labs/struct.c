#include <stdio.h>

struct Complex {
    double real;
    double imag;
};

// Multiply struct takes two complex numbers and returns a new complex number representing their product
struct Complex multiply_complex(struct Complex x, struct Complex y) {
    struct Complex result;
    result.real = x.real * y.real - x.imag * y.imag;
    result.imag = x.real * y.imag + x.imag * y.real;
    return result;
};

int main(void) {
    struct Complex a = {2.0, 3.0};  
    struct Complex b = {1.0, 4.0};   

    struct Complex c = multiply_complex(a, b);

    printf("(%g + %gi) * (%g + %gi) = %g + %gi\n",
        a.real, a.imag,
        b.real, b.imag,
        c.real, c.imag);
    return 0;
}