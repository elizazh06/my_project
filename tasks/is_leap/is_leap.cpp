#include "is_leap.h"

#include <cstdint>

bool IsLeap(int year) {
    constexpr int32_t EXCEPTION1 = 100;
    constexpr int32_t EXCEPTION2 = 400;
    constexpr int32_t LeapDivisor = 4;
    return year % EXCEPTION2 == 0 || (year % EXCEPTION1 && year % LeapDivisor == 0);
}
