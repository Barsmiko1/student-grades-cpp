#include "Split.h"

#include <algorithm>
#include <iterator>

bool compareByGrade(const Student& a, const Student& b) {
    return a.getFinalGrade() > b.getFinalGrade();
}

bool isFailed(const Student& student) {
    return student.getFinalGrade() < 5.0;
}

void sortByGrade(std::vector<Student>& students) {
    std::sort(students.begin(), students.end(), compareByGrade);
}

void sortByGrade(std::list<Student>& students) {
    students.sort(compareByGrade);
}

void sortByGrade(std::deque<Student>& students) {
    std::sort(students.begin(), students.end(), compareByGrade);
}

void splitStrategy1(const std::vector<Student>& students, std::vector<Student>& passed, std::vector<Student>& failed) {
    for (const Student& student : students) {
        if (isFailed(student)) {
            failed.push_back(student);
        } else {
            passed.push_back(student);
        }
    }
}

void splitStrategy1(const std::list<Student>& students, std::list<Student>& passed, std::list<Student>& failed) {
    for (const Student& student : students) {
        if (isFailed(student)) {
            failed.push_back(student);
        } else {
            passed.push_back(student);
        }
    }
}

void splitStrategy1(const std::deque<Student>& students, std::deque<Student>& passed, std::deque<Student>& failed) {
    for (const Student& student : students) {
        if (isFailed(student)) {
            failed.push_back(student);
        } else {
            passed.push_back(student);
        }
    }
}

void splitStrategy2(std::vector<Student>& students, std::vector<Student>& failed) {
    while (!students.empty() && isFailed(students.back())) {
        failed.push_back(students.back());
        students.pop_back();
    }
}

void splitStrategy2(std::list<Student>& students, std::list<Student>& failed) {
    while (!students.empty() && isFailed(students.back())) {
        failed.push_back(students.back());
        students.pop_back();
    }
}

void splitStrategy2(std::deque<Student>& students, std::deque<Student>& failed) {
    while (!students.empty() && isFailed(students.back())) {
        failed.push_back(students.back());
        students.pop_back();
    }
}

void splitWithAlgorithms(std::vector<Student>& students, std::vector<Student>& failed) {
    std::vector<Student>::iterator firstFailed = std::find_if(students.begin(), students.end(), isFailed);
    std::copy(firstFailed, students.end(), std::back_inserter(failed));
    students.erase(firstFailed, students.end());
}

void splitWithAlgorithms(std::list<Student>& students, std::list<Student>& failed) {
    std::list<Student>::iterator firstFailed = std::find_if(students.begin(), students.end(), isFailed);
    std::copy(firstFailed, students.end(), std::back_inserter(failed));
    students.erase(firstFailed, students.end());
}

void splitWithAlgorithms(std::deque<Student>& students, std::deque<Student>& failed) {
    std::deque<Student>::iterator firstFailed = std::find_if(students.begin(), students.end(), isFailed);
    std::copy(firstFailed, students.end(), std::back_inserter(failed));
    students.erase(firstFailed, students.end());
}
