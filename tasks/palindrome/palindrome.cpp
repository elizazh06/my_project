#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    int first_pointer = 0;
    int second_pointer = static_cast<int>(str.size()) - 1;
    while (first_pointer < second_pointer) {
        while (first_pointer < second_pointer && str[first_pointer] == ' ') {
            first_pointer++;
        }
        while (first_pointer < second_pointer && str[second_pointer] == ' ') {
            second_pointer--;
        }
        if (str[first_pointer] != str[second_pointer]) {
            return false;
        }
        first_pointer++;
        second_pointer--;
    }
    return true;
}
