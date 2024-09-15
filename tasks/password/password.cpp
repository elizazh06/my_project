#include "password.h"

bool ValidatePassword(const std::string& password) {
    // NOLINTBEGIN
    constexpr char MIN_SYMBOL = 33;
    constexpr char MAX_SYMBOL = 126;
    constexpr int32_t MIN_SIZE = 8;
    constexpr int32_t MAX_SIZE = 14;
    constexpr int32_t MIN_DIFFERENT = 3;
    // NOLINTEND
    bool has_small = false;
    bool has_capital = false;
    bool has_digit = false;
    bool has_other = false;
    for (int i = 0; i < static_cast<int>(password.size()); ++i) {
        char c = password[i];
        if (c < MIN_SYMBOL || MAX_SYMBOL < c) {
            return false;
        }
        if (islower(c)) {
            has_small = true;
        } else if (isupper(c)) {
            has_capital = true;
        } else if (isdigit(c)) {
            has_digit = true;
        } else {
            has_other = true;
        }
    }
    bool right_size = MIN_SIZE <= password.size() && password.size() <= MAX_SIZE;
    int32_t different = static_cast<int32_t>(has_capital) + static_cast<int32_t>(has_small)
                        + static_cast<int32_t>(has_digit) + static_cast<int32_t>(has_other);
    return  right_size && has_small + different >= MIN_DIFFERENT;
}
