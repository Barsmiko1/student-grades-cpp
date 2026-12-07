#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Files.h"
#include "Input.h"
#include "SpeedTest.h"
#include "Student.h"

void showMenu() {
    std::cout << "What do you want to do?\n";
    std::cout << "  1 - type students and marks by hand\n";
    std::cout << "  2 - type students and get random marks\n";
    std::cout << "  3 - read students from a file\n";
    std::cout << "  4 - generate the five test files\n";
    std::cout << "  5 - split the test files into passed and failed and measure the time\n";
    std::cout << "  0 - exit\n";
}

int main() {
    srand(time(0));

    while (true) {
        showMenu();
        int choice = readNumber("Your choice: ", 0, 5);
        if (choice == 0) {
            break;
        }

        try {
            if (choice == 1) {
                std::vector<Student> students = enterByHand();
                printStudents(students, askUseMedian());
            } else if (choice == 2) {
                std::vector<Student> students = enterWithRandomMarks();
                printStudents(students, askUseMedian());
            } else if (choice == 3) {
                std::cout << "File name (press Enter for Students.txt): ";
                std::string fileName;
                std::getline(std::cin, fileName);
                if (fileName.empty()) {
                    fileName = "Students.txt";
                }
                std::vector<Student> students;
                readFile(fileName, students);
                printStudents(students, askUseMedian());
            } else if (choice == 4) {
                int homeworkCount = readNumber("How many homework marks should each student get? ", 1, 20);
                generateTestFiles(homeworkCount);
            } else if (choice == 5) {
                std::cout << "\nWhich container should hold the students?\n";
                std::cout << "  1 - std::vector\n";
                std::cout << "  2 - std::list\n";
                std::cout << "  3 - std::deque\n";
                std::cout << "  4 - all three\n";
                int containerChoice = readNumber("Your choice: ", 1, 4);

                std::cout << "\nHow to split the students?\n";
                std::cout << "  1 - strategy 1: copy into two new containers (passed and failed)\n";
                std::cout << "  2 - strategy 2: move failed students out of the students container\n";
                std::cout << "  3 - strategy 2 written with <algorithm> functions\n";
                int strategy = readNumber("Your choice: ", 1, 3);

                runSpeedTest(containerChoice, strategy, askUseMedian());
            }
        } catch (const std::runtime_error& e) {
            std::cout << "Error: " << e.what() << "\n\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "Error in data: " << e.what() << "\n\n";
        } catch (const std::out_of_range& e) {
            std::cout << "Error in data: " << e.what() << "\n\n";
        }
    }

    return 0;
}
