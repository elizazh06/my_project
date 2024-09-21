#include "tests_checking.h"

#include <deque>

std::vector<std::string> StudentsOrder(const std::vector<StudentAction>& student_actions,
                                       const std::vector<size_t>& queries) {
    std::deque<std::string> order;
    for (auto &action : student_actions) {
        if (action.side == Side::Top) {
            order.push_front(action.name);
        } else {
            order.push_back(action.name);
        }
    }
    std::vector<std::string> answer;
    for (auto query : queries) {
        answer.push_back(order[query - 1]);
    }
    return answer;
}
