#include "admission.h"

#include <algorithm>

bool operator<(Date date1, Date date2) {
    return std::tie(date1.year, date1.month, date1.day) < std::tie(date2.year, date2.month, date2.day);
}

bool StudentComparator(const Student* student1, const Student* student2) {
    return std::tie(student1->name, student1->birth_date) < std::tie(student2->name, student2->birth_date);
}

bool ApplicantComparator(const Applicant* applicant1, const Applicant* applicant2) {
    int points1 = -applicant1->points;
    int points2 = -applicant2->points;
    return std::tie(points1, applicant1->student.birth_date, applicant1->student.name) <
           std::tie(points2, applicant2->student.birth_date, applicant2->student.name);
}

AdmissionTable FillUniversities(const std::vector<University>& universities, const std::vector<Applicant>& applicants) {
    std::vector<const Applicant*> ordered_by_points;
    for (auto& applicant : applicants) {
        ordered_by_points.push_back(&applicant);
    }
    std::sort(ordered_by_points.begin(), ordered_by_points.end(), ApplicantComparator);
    std::unordered_map<std::string, size_t> places_left;
    for (auto& university : universities) {
        places_left[university.name] = university.max_students;
    }
    AdmissionTable result;
    for (auto& applicant : ordered_by_points) {
        for (auto& university : applicant->wish_list) {
            if (places_left[university]) {
                --places_left[university];
                result[university].push_back(&(applicant->student));
                break;
            }
        }
    }
    for (auto& [university, students] : result) {
        std::sort(students.begin(), students.end(), StudentComparator);
    }
    return result;
}
