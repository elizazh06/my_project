#include "scorer.h"

#include <algorithm>
#include <unordered_map>

bool EventComparator(Event& event1, Event event2) {
    return event1.time < event2.time;
}

ScoreTable GetScoredStudents(const Events& events, time_t score_time) {
    Events ordered_by_time = events;
    std::sort(ordered_by_time.begin(), ordered_by_time.end(), EventComparator);
    std::unordered_map<StudentName, std::set<TaskName>> success;
    std::unordered_map<StudentName, std::set<TaskName>> open;
    for (auto& event : ordered_by_time) {
        if (event.time > score_time) {
            break;
        }
        if (event.event_type == EventType::CheckFailed) {
            success[event.student_name].erase(event.task_name);
        } else if (event.event_type == EventType::CheckSuccess) {
            success[event.student_name].insert(event.task_name);
        } else if (event.event_type == EventType::MergeRequestOpen) {
            open[event.student_name].insert(event.task_name);
        } else if (event.event_type == EventType::MergeRequestClosed) {
            open[event.student_name].erase(event.task_name);
        }
    }
    ScoreTable result;
    for (auto& [student, tasks] : success) {
        for (auto& task : tasks) {
            if (!open[student].contains(task)) {
                result[student].insert(task);
            }
        }
    }
    return result;
}
