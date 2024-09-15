#include "is_leap.h"

#include <cstdint>

bool IsLeap(int year) {
    constexpr int32_t EXCEPTION1 = 100; // NOLINT
    constexpr int32_t EXCEPTION2 = 400; // NOLINT
    constexpr int32_t LEAP_DIVISOR = 4; // NOLINT
    return year % EXCEPTION2 == 0 || (year % EXCEPTION1 && year % LEAP_DIVISOR == 0);
}
