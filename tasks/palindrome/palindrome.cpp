#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    int i = 0;
    int j = static_cast<int>(str.size()) - 1;
    while (i < j) {
        while (i < j && str[i] == ' ') {
            i++;
        }
        while (i < j && str[j] == ' ') {
            j--;
        }
        if (str[i] != str[j]) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}
