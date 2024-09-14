#include "fibonacci.h"

int64_t CalculateNthFibonacci(int64_t n) {
    int64_t prev = 0;
    int64_t next = 1;
    for (int i = 0; i < n; ++i) {
        int64_t sum = prev + next;
        prev = next;
        next = sum;
    }
    return prev;
}
