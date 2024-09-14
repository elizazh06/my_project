#include "password.h"

bool ValidatePassword(const std::string& password) {
    constexpr int min_symb = 33;
    constexpr int max_symb = 126;
    constexpr int min_size = 8;
    constexpr int max_size = 14;
    constexpr int min_dif = 3;
    int small = 0;
    int capital = 0;
    int digit = 0;
    int other = 0;
    for (auto c: password) {
        if (c < min_symb || max_symb < c) {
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
    return min_size <= password.size() && password.size() <= max_size && small + capital + digit + other >= min_dif;
}
