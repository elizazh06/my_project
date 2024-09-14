#include "reduce_fraction.h"

int64_t Gcd(int64_t a, int64_t b) {
    while (b != 0) {
        int64_t temp = a % b;
        a = b;
        b = temp;
    }
    return a;
}

int64_t ReduceFraction(int64_t numerator, int64_t denominator) {
    int64_t greatest_common_divisor = Gcd(numerator, denominator);
    return numerator / greatest_common_divisor + denominator / greatest_common_divisor;
}
