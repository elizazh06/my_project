#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    if (str.empty()) {
        return true;
    }
    size_t first_pointer = 0;
    size_t second_pointer = str.size() - 1;
    while (first_pointer < second_pointer) {
        while (first_pointer < second_pointer && str[first_pointer] == ' ') {
            ++first_pointer;
        }
        while (first_pointer < second_pointer && str[second_pointer] == ' ') {
            --second_pointer;
        }
        if (str[first_pointer] != str[second_pointer]) {
            return false;
        }
        if (first_pointer == second_pointer) {
            break;
        }
        ++first_pointer;
        --second_pointer;
    }
    return true;
}
