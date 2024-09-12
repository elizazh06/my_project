#include "password.h"

bool ValidatePassword(const std::string& password) {
    int small = 0;
    int capital = 0;
    int digit = 0;
    int other = 0;
    for (auto c: password) {
        if (c < 33 || 126 < c) {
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
    return 8 <= password.size() && password.size() <= 14 && small + capital + digit + other >= 3;
}
