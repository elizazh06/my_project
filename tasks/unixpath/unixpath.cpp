#include "unixpath.h"

#include <vector>

std::vector<std::string_view> SplitPath(std::string_view& str) {
    std::vector<std::string_view> answer;
    for (size_t pointer = 0; pointer < str.size();) {
        size_t next_divider = std::min(str.find('/', pointer), str.size());
        std::string_view new_part = str.substr(pointer, next_divider - pointer);
        answer.push_back(new_part);
        pointer = next_divider + 1;
    }
    return answer;
}

void FollowPath(std::vector<std::string_view>& actions, std::vector<std::string_view>& current_path) {
    for (auto& action : actions) {
        if (action == "..") {
            if (!current_path.empty()) {
                current_path.pop_back();
            }
        } else if (action.empty() || action == ".") {
            continue;
        } else {
            current_path.push_back(action);
        }
    }
}

std::string NormalizePath(std::string_view current_working_dir, std::string_view path) {
    std::vector<std::string_view> current_directory = SplitPath(current_working_dir);
    std::vector<std::string_view> actions = SplitPath(path);
    std::vector<std::string_view> normalised_path;
    if (path[0] == '/') {
        FollowPath(actions, normalised_path);
    } else {
        FollowPath(current_directory, normalised_path);
        FollowPath(actions, normalised_path);
    }

    std::string answer;
    for (auto directory : normalised_path) {
        answer += "/" + std::string(directory);
    }
    if (answer.empty()) {
        answer = "/";
    }
    return answer;
}
