#include "admission.h"

#include <algorithm>

bool operator< (Date date1, Date date2) {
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
    std::vector<const Applicant*> ordered;
    for (auto& applicant : applicants) {
        ordered.push_back(&applicant);
    }
    std::sort(ordered.begin(), ordered.end(), ApplicantComparator);
    std::unordered_map<std::string, size_t> count;
    std::unordered_map<std::string, const University*> university_by_name;
    for (auto& university : universities) {
        university_by_name[university.name] = &university;
    }
    AdmissionTable result;
    for (auto& applicant : ordered) {
        for (auto& name : applicant->wish_list) {
            if (count[name] < university_by_name[name]->max_students) {
                ++count[name];
                result[name].push_back(&(applicant->student));
                break;
            }
        }
    }
    for (auto& [university, students] : result) {
        std::sort(students.begin(), students.end(), StudentComparator);
    }
    return result;
}
