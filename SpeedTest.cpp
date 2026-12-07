#include "SpeedTest.h"

#include <deque>
#include <iomanip>
#include <iostream>
#include <list>
#include <stdexcept>
#include <vector>

#include "Files.h"
#include "Split.h"
#include "Student.h"
#include "Timer.h"

const int SIZES[5] = {1000, 10000, 100000, 1000000, 10000000};

void generateTestFiles(int homeworkCount) {
    for (int size : SIZES) {
        std::string fileName = "test" + std::to_string(size) + ".txt";
        Timer timer;
        generateFile(fileName, size, homeworkCount);
        std::cout << "Created " << fileName << " in " << std::fixed << std::setprecision(3)
                  << timer.elapsed() << " s\n";
    }
}

void printTimes(std::string container, int studentCount, double readTime, double sortTime, double splitTime, double writeTime, double totalTime) {
    std::cout << std::fixed << std::setprecision(3)
              << std::left << std::setw(10) << container
              << std::right << std::setw(10) << studentCount
              << std::setw(10) << readTime
              << std::setw(10) << sortTime
              << std::setw(10) << splitTime
              << std::setw(10) << writeTime
              << std::setw(10) << totalTime << "\n";
}

void testVector(int studentCount, int strategy, bool useMedian) {
    std::string number = std::to_string(studentCount);
    Timer totalTimer;
    Timer timer;

    std::vector<Student> students;
    readFile("test" + number + ".txt", students);
    for (Student& student : students) {
        student.calculateFinalGrade(useMedian);
    }
    double readTime = timer.elapsed();

    timer.reset();
    sortByGrade(students);
    double sortTime = timer.elapsed();

    timer.reset();
    std::vector<Student> passed;
    std::vector<Student> failed;
    if (strategy == 1) {
        splitStrategy1(students, passed, failed);
    } else if (strategy == 2) {
        splitStrategy2(students, failed);
    } else {
        splitWithAlgorithms(students, failed);
    }
    double splitTime = timer.elapsed();

    timer.reset();
    if (strategy == 1) {
        writeFile("passed" + number + ".txt", passed);
    } else {
        writeFile("passed" + number + ".txt", students);
    }
    writeFile("failed" + number + ".txt", failed);
    double writeTime = timer.elapsed();

    printTimes("vector", studentCount, readTime, sortTime, splitTime, writeTime, totalTimer.elapsed());
}

void testList(int studentCount, int strategy, bool useMedian) {
    std::string number = std::to_string(studentCount);
    Timer totalTimer;
    Timer timer;

    std::list<Student> students;
    readFile("test" + number + ".txt", students);
    for (Student& student : students) {
        student.calculateFinalGrade(useMedian);
    }
    double readTime = timer.elapsed();

    timer.reset();
    sortByGrade(students);
    double sortTime = timer.elapsed();

    timer.reset();
    std::list<Student> passed;
    std::list<Student> failed;
    if (strategy == 1) {
        splitStrategy1(students, passed, failed);
    } else if (strategy == 2) {
        splitStrategy2(students, failed);
    } else {
        splitWithAlgorithms(students, failed);
    }
    double splitTime = timer.elapsed();

    timer.reset();
    if (strategy == 1) {
        writeFile("passed" + number + ".txt", passed);
    } else {
        writeFile("passed" + number + ".txt", students);
    }
    writeFile("failed" + number + ".txt", failed);
    double writeTime = timer.elapsed();

    printTimes("list", studentCount, readTime, sortTime, splitTime, writeTime, totalTimer.elapsed());
}

void testDeque(int studentCount, int strategy, bool useMedian) {
    std::string number = std::to_string(studentCount);
    Timer totalTimer;
    Timer timer;

    std::deque<Student> students;
    readFile("test" + number + ".txt", students);
    for (Student& student : students) {
        student.calculateFinalGrade(useMedian);
    }
    double readTime = timer.elapsed();

    timer.reset();
    sortByGrade(students);
    double sortTime = timer.elapsed();

    timer.reset();
    std::deque<Student> passed;
    std::deque<Student> failed;
    if (strategy == 1) {
        splitStrategy1(students, passed, failed);
    } else if (strategy == 2) {
        splitStrategy2(students, failed);
    } else {
        splitWithAlgorithms(students, failed);
    }
    double splitTime = timer.elapsed();

    timer.reset();
    if (strategy == 1) {
        writeFile("passed" + number + ".txt", passed);
    } else {
        writeFile("passed" + number + ".txt", students);
    }
    writeFile("failed" + number + ".txt", failed);
    double writeTime = timer.elapsed();

    printTimes("deque", studentCount, readTime, sortTime, splitTime, writeTime, totalTimer.elapsed());
}

void runSpeedTest(int containerChoice, int strategy, bool useMedian) {
    std::cout << "\nStrategy " << strategy;
    if (strategy == 3) {
        std::cout << " (strategy 2 with <algorithm>)";
    }
    std::cout << ", time in seconds:\n";
    std::cout << std::left << std::setw(10) << "Container"
              << std::right << std::setw(10) << "Students" << std::setw(10) << "Read"
              << std::setw(10) << "Sort" << std::setw(10) << "Split"
              << std::setw(10) << "Write" << std::setw(10) << "Total" << "\n";

    for (int size : SIZES) {
        try {
            if (containerChoice == 1 || containerChoice == 4) {
                testVector(size, strategy, useMedian);
            }
            if (containerChoice == 2 || containerChoice == 4) {
                testList(size, strategy, useMedian);
            }
            if (containerChoice == 3 || containerChoice == 4) {
                testDeque(size, strategy, useMedian);
            }
        } catch (const std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    std::cout << "\n";
}
