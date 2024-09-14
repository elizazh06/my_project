#include "password.h"

bool ValidatePassword(const std::string& password) {
    // NOLINTBEGIN
    constexpr int MIN_SYMB = 33;
    constexpr int MAX_SYMB = 126;
    constexpr int MIN_SIZE = 8;
    constexpr int MAX_SIZE = 14;
    constexpr int MIN_DIF = 3;
    // NOLINTEND
    int small = 0;
    int capital = 0;
    int digit = 0;
    int other = 0;
    for (int i = 0; i < static_cast<int>(password.size()); ++i) {
        char c = password[i];
        if (c < MIN_SYMB || MAX_SYMB < c) {
            return false;
        }
        if ('a' <= c && c <= 'z') {
            small = 1;
        } else if ('A' <= c && c <= 'Z') {
            capital = 1;
        } else if ('0' <= c && c <= '9') {
            digit = 1;
        } else {
            other = 1;
        }
    }
    return MIN_SIZE <= password.size() && password.size() <= MAX_SIZE && small + capital + digit + other >= MIN_DIF;
}
