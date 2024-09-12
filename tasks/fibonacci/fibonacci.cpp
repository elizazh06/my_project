#include "fibonacci.h"

int64_t CalculateNthFibonacci(int64_t n) {
    int64_t a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        int64_t c = a + b;
        a = b;
        b = c;
    }
    return a;
}
