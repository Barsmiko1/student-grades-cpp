#include "Files.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

void generateFile(std::string fileName, int studentCount, int homeworkCount) {
    std::ofstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot create file " + fileName);
    }

    file << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname";
    for (int i = 1; i <= homeworkCount; i++) {
        file << std::setw(5) << "HW" + std::to_string(i);
    }
    file << "Exam\n";

    for (int i = 1; i <= studentCount; i++) {
        file << std::setw(15) << "Name" + std::to_string(i);
        file << std::setw(15) << "Surname" + std::to_string(i);
        for (int j = 0; j <= homeworkCount; j++) {
            file << std::setw(5) << rand() % 10 + 1;
        }
        file << "\n";
    }
}

bool compareByGrade(const Student& a, const Student& b) {
    return a.getFinalGrade() > b.getFinalGrade();
}

void readFile(std::string fileName, std::vector<Student>& students) {
    std::ifstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot open file " + fileName);
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream lineStream(line);
        Student student;
        lineStream >> student;
        students.push_back(student);
    }
}

void writeFile(std::string fileName, const std::vector<Student>& students) {
    std::ofstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot create file " + fileName);
    }

    file << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname" << "Final\n";
    for (const Student& student : students) {
        file << student << "\n";
    }
}

void sortByGrade(std::vector<Student>& students) {
    std::sort(students.begin(), students.end(), compareByGrade);
}

void splitStudents(const std::vector<Student>& students, std::vector<Student>& passed, std::vector<Student>& failed) {
    for (const Student& student : students) {
        if (student.getFinalGrade() < 5.0) {
            failed.push_back(student);
        } else {
            passed.push_back(student);
        }
    }
}

void readFile(std::string fileName, std::list<Student>& students) {
    std::ifstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot open file " + fileName);
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream lineStream(line);
        Student student;
        lineStream >> student;
        students.push_back(student);
    }
}

void writeFile(std::string fileName, const std::list<Student>& students) {
    std::ofstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot create file " + fileName);
    }

    file << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname" << "Final\n";
    for (const Student& student : students) {
        file << student << "\n";
    }
}

void sortByGrade(std::list<Student>& students) {
    students.sort(compareByGrade);
}

void splitStudents(const std::list<Student>& students, std::list<Student>& passed, std::list<Student>& failed) {
    for (const Student& student : students) {
        if (student.getFinalGrade() < 5.0) {
            failed.push_back(student);
        } else {
            passed.push_back(student);
        }
    }
}

void readFile(std::string fileName, std::deque<Student>& students) {
    std::ifstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot open file " + fileName);
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream lineStream(line);
        Student student;
        lineStream >> student;
        students.push_back(student);
    }
}

void writeFile(std::string fileName, const std::deque<Student>& students) {
    std::ofstream file(fileName);
    if (!file) {
        throw std::runtime_error("cannot create file " + fileName);
    }

    file << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname" << "Final\n";
    for (const Student& student : students) {
        file << student << "\n";
    }
}

void sortByGrade(std::deque<Student>& students) {
    std::sort(students.begin(), students.end(), compareByGrade);
}

void splitStudents(const std::deque<Student>& students, std::deque<Student>& passed, std::deque<Student>& failed) {
    for (const Student& student : students) {
        if (student.getFinalGrade() < 5.0) {
            failed.push_back(student);
        } else {
            passed.push_back(student);
        }
    }
}
