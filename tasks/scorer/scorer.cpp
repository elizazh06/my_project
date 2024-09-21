#include "scorer.h"

#include <unordered_map>

#include <algorithm>

bool Comparator(Event& event1, Event event2) {
    return event1.time < event2.time;
}

ScoreTable GetScoredStudents(const Events& events, time_t score_time) {
    Events ordered = events;
    std::sort(ordered.begin(), ordered.end(), Comparator);
    std::unordered_map<StudentName, std::unordered_map<TaskName, bool>> success;
    std::unordered_map<StudentName, std::unordered_map<TaskName, bool>> open;
    for (auto& event : ordered) {
        if (event.time > score_time) {
            break;
        }
        if (event.event_type == EventType::CheckFailed) {
            success[event.student_name][event.task_name] = false;
        } else if (event.event_type == EventType::CheckSuccess) {
            success[event.student_name][event.task_name] = true;
        } else if (event.event_type == EventType::MergeRequestOpen) {
            open[event.student_name][event.task_name] = true;
        } else if (event.event_type == EventType::MergeRequestClosed) {
            open[event.student_name][event.task_name] = false;
        }
    }
    ScoreTable result;
    for (auto& [student, tasks] : success) {
        for (auto& [task, succeeded] : tasks) {
            if (succeeded && !open[student][task]) {
                result[student].insert(task);
            }
        }
    }
    return result;
}
