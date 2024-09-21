#include "unixpath.h"

#include <vector>

std::vector<std::string_view> Split(std::string_view& str) {
    std::vector<std::string_view> answer;
    size_t pointer = 0;
    while (pointer < str.size()) {
        size_t next_divider = std::min(str.find('/', pointer), str.size());
        std::string_view new_part = str.substr(pointer, next_divider - pointer);
        if (answer.empty() || !new_part.empty()) {
            answer.push_back(new_part);
        }
        pointer = next_divider + 1;
    }
    return answer;
}

std::string NormalizePath(std::string_view current_working_dir, std::string_view path) {
    std::vector<std::string_view> current_directory = Split(current_working_dir);
    std::vector<std::string_view> changes = Split(path);
    size_t current_place = current_directory.size() - 1;
    if (path[0] == '/') {
        current_place = 0;
    }
    for (auto& change : changes) {
        if (change == "..") {
            if (current_place > 0) {
                current_place--;
            }
        } else if (change.empty() || change == ".") {
            continue;
        } else if (current_place + 1 == current_directory.size()) {
            current_directory.push_back(change);
            ++current_place;
        } else {
            ++current_place;
            current_directory[current_place] = change;
        }
    }
    std::string answer;
    for (size_t i = 0; i <= current_place; ++i) {
        answer += std::string(current_directory[i]) + "/";
    }
    if (answer.size() > 1) {
        answer.pop_back();
    }
    return answer;
}
