#include "is_leap.h"

bool IsLeap(int year) {
    constexpr int exception1 = 100;
    constexpr int exception2 = 400;
    constexpr int leap_divisor = 4;
    return year % exception2 == 0 || (year % exception1 && year % leap_divisor == 0);
}
