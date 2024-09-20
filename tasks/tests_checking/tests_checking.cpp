#include "tests_checking.h"

#include <deque>

std::vector<std::string> StudentsOrder(const std::vector<StudentAction>& student_actions,
                                       const std::vector<size_t>& queries) {
    std::deque<std::string> current_order;
    for (size_t i = 0; i < student_actions.size(); ++i) {
        if (student_actions[i].side == Side::Top) {
            current_order.push_front(student_actions[i].name);
        } else {
            current_order.push_back(student_actions[i].name);
        }
    }
    std::vector<std::string> checking_order;
    while (!current_order.empty()) {
        checking_order.push_back(current_order.front());
        current_order.pop_front();
    }
    std::vector<std::string> answer;
    for (size_t i = 0; i < queries.size(); ++i) {
        answer.push_back(checking_order[queries[i] - 1]);
    }
    return answer;
}
