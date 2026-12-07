#include "Input.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

int readNumber(std::string question, int min, int max) {
    while (true) {
        std::cout << question;
        std::string text;
        if (!std::getline(std::cin, text)) {
            return min;
        }

        try {
            int number = std::stoi(text);
            if (number >= min && number <= max) {
                return number;
            }
            std::cout << "Please enter a number from " << min << " to " << max << ".\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "That is not a number.\n";
        } catch (const std::out_of_range& e) {
            std::cout << "That number is too big.\n";
        }
    }
}

bool askUseMedian() {
    std::cout << "\nHow to count the homework part of the final grade?\n";
    std::cout << "  1 - average\n";
    std::cout << "  2 - median\n";
    int choice = readNumber("Your choice: ", 1, 2);
    return choice == 2;
}

std::vector<Student> enterByHand() {
    std::cout << "\nType one student per line: Name Surname HW1 HW2 ... Exam\n";
    std::cout << "The last number is the exam. Press Enter on an empty line to finish.\n";

    std::vector<Student> students;
    std::string line;
    while (std::getline(std::cin, line) && !line.empty()) {
        try {
            std::istringstream lineStream(line);
            Student student;
            lineStream >> student;
            students.push_back(student);
        } catch (const std::invalid_argument& e) {
            std::cout << "Wrong line: " << e.what() << ". Try again.\n";
        } catch (const std::out_of_range& e) {
            std::cout << "Wrong line: " << e.what() << ". Try again.\n";
        }
    }
    return students;
}

std::vector<Student> enterWithRandomMarks() {
    int homeworkCount = readNumber("How many homework marks should each student get? ", 1, 20);

    std::cout << "\nType one student per line: Name Surname\n";
    std::cout << "Press Enter on an empty line to finish.\n";

    std::vector<Student> students;
    std::string line;
    while (std::getline(std::cin, line) && !line.empty()) {
        std::istringstream lineStream(line);
        std::string name;
        std::string surname;
        if (lineStream >> name >> surname) {
            Student student(name, surname);
            student.generateRandomMarks(homeworkCount);
            students.push_back(student);
        } else {
            std::cout << "Please type a name and a surname.\n";
        }
    }
    return students;
}

bool compareByName(const Student& a, const Student& b) {
    if (a.getName() == b.getName()) {
        return a.getSurname() < b.getSurname();
    }
    return a.getName() < b.getName();
}

void printStudents(std::vector<Student>& students, bool useMedian) {
    if (students.empty()) {
        std::cout << "There are no students.\n";
        return;
    }

    for (Student& student : students) {
        student.calculateFinalGrade(useMedian);
    }
    std::sort(students.begin(), students.end(), compareByName);

    std::string title = "Final (Avg.)";
    if (useMedian) {
        title = "Final (Med.)";
    }

    std::cout << "\n" << std::left << std::setw(15) << "Name" << std::setw(15) << "Surname" << title << "\n";
    std::cout << std::string(42, '-') << "\n";
    for (const Student& student : students) {
        std::cout << student << "\n";
    }
    std::cout << "\n";
}
