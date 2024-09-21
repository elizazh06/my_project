#include "sort_students.h"

#include <algorithm>

bool operator< (Date date1, Date date2) {
    return std::tie(date1.year, date1.month, date1.day) < std::tie(date2.year, date2.month, date2.day);
}

bool operator!= (Date& date1, Date& date2) {
    return std::tie(date1.year, date1.month, date1.day) != std::tie(date2.year, date2.month, date2.day);
}

bool ComparatorDate(Student& student1, Student& student2) {
    return std::tie(student1.birth_date, student1.last_name, student1.name) <
           std::tie(student2.birth_date, student2.last_name, student2.name);
}

bool ComparatorName(Student student1, Student student2) {
    return std::tie(student1.last_name, student1.name, student1.birth_date) <
           std::tie(student2.last_name, student2.name, student2.birth_date);
}

void SortStudents(std::vector<Student>& students, SortKind sortKind) {
    if (sortKind == SortKind::Name) {
        std::sort(students.begin(), students.end(), ComparatorName);
    } else {
        std::sort(students.begin(), students.end(), ComparatorDate);
    }
}
