#include "reduce_fraction.h"

int64_t gcd(int64_t a, int64_t b) {
    while (b) {
        int64_t c = a % b;
        a = b;
        b = c;
    }
    return a;
}

int64_t ReduceFraction(int64_t numerator, int64_t denominator) {
    return (numerator + denominator) / gcd(numerator, denominator);
}
