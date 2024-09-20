#include "sort_students.h"

#include <algorithm>

bool operator< (Date date1, Date date2) {
    if (date1.year != date2.year) {
        return date1.year < date2.year;
    }
    if (date1.month != date2.month) {
        return date1.month < date2.month;
    }
    return date1.day < date2.day;
}

bool operator!= (Date date1, Date date2) {
    bool flag1 = date1.day != date2.day;
    bool flag2 = date1.month != date2.month;
    bool flag3 = date1.year != date2.year;
    return flag1 || flag2 || flag3;
}

bool ComparatorDate(Student student1, Student student2) {
    if (student1.birth_date != student2.birth_date) {
        return student1.birth_date < student2.birth_date;
    }
    if (student1.last_name != student2.last_name) {
        return student1.last_name < student2.last_name;
    }
    return student1.name < student2.name;
}

bool ComparatorName(Student student1, Student student2) {
    if (student1.last_name != student2.last_name) {
        return student1.last_name < student2.last_name;
    }
    if (student1.name != student2.name) {
        return student1.name < student2.name;
    }
    return student1.birth_date != student2.birth_date;
}

void SortStudents(std::vector<Student>& students, SortKind sortKind) {
    if (sortKind == SortKind::Name) {
        std::sort(students.begin(), students.end(), ComparatorName);
    } else {
        std::sort(students.begin(), students.end(), ComparatorDate);
    }
}
