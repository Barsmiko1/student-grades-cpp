#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class Student {
public:
    Student() {
        exam = 0;
        finalGrade = 0;
    }

    Student(std::string newName, std::string newSurname) {
        name = newName;
        surname = newSurname;
        exam = 0;
        finalGrade = 0;
    }

    Student(const Student& other) {
        name = other.name;
        surname = other.surname;
        homework = other.homework;
        exam = other.exam;
        finalGrade = other.finalGrade;
    }

    Student& operator=(const Student& other) {
        if (this != &other) {
            name = other.name;
            surname = other.surname;
            homework = other.homework;
            exam = other.exam;
            finalGrade = other.finalGrade;
        }
        return *this;
    }

    ~Student() {
        homework.clear();
    }

    std::string getName() const {
        return name;
    }

    std::string getSurname() const {
        return surname;
    }

    void generateRandomMarks(int homeworkCount) {
        homework.clear();
        for (int i = 0; i < homeworkCount; i++) {
            homework.push_back(rand() % 10 + 1);
        }
        exam = rand() % 10 + 1;
    }

    void calculateFinalGrade(bool useMedian) {
        double homeworkResult;
        if (useMedian) {
            homeworkResult = median();
        } else {
            homeworkResult = average();
        }
        finalGrade = 0.4 * homeworkResult + 0.6 * exam;
    }

    friend std::istream& operator>>(std::istream& in, Student& student) {
        in >> student.name >> student.surname;

        student.homework.clear();
        int mark;
        while (in >> mark) {
            student.homework.push_back(mark);
        }

        if (student.homework.size() < 2) {
            in.setstate(std::ios::failbit);
            return in;
        }

        in.clear();
        student.exam = student.homework.back();
        student.homework.pop_back();
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const Student& student) {
        out << std::left << std::setw(15) << student.name
            << std::setw(15) << student.surname
            << std::fixed << std::setprecision(2) << student.finalGrade;
        return out;
    }

private:
    std::string name;
    std::string surname;
    std::vector<int> homework;
    int exam;
    double finalGrade;

    double average() const {
        double sum = 0;
        for (int mark : homework) {
            sum = sum + mark;
        }
        return sum / homework.size();
    }

    double median() const {
        std::vector<int> sorted = homework;
        std::sort(sorted.begin(), sorted.end());

        int size = sorted.size();
        int middle = size / 2;

        if (size % 2 == 0) {
            return (sorted[middle - 1] + sorted[middle]) / 2.0;
        }
        return sorted[middle];
    }
};

int readNumber(std::string question, int min, int max) {
    while (true) {
        std::cout << question;
        std::string text;
        if (!std::getline(std::cin, text)) {
            return min;
        }

        std::istringstream textStream(text);
        int number;
        if (textStream >> number && number >= min && number <= max) {
            return number;
        }
        std::cout << "Please enter a number from " << min << " to " << max << ".\n";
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
        std::istringstream lineStream(line);
        Student student;
        if (lineStream >> student) {
            students.push_back(student);
        } else {
            std::cout << "Wrong line, try again.\n";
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

std::vector<Student> readFile(std::string fileName) {
    std::vector<Student> students;
    std::ifstream file(fileName);
    if (!file) {
        std::cout << "Cannot open file " << fileName << "\n";
        return students;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::istringstream lineStream(line);
        Student student;
        if (lineStream >> student) {
            students.push_back(student);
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

int main() {
    srand(time(0));

    std::cout << "How do you want to give the results?\n";
    std::cout << "  1 - type students and marks by hand\n";
    std::cout << "  2 - type students and get random marks\n";
    std::cout << "  3 - read students from a file\n";
    int choice = readNumber("Your choice: ", 1, 3);

    std::vector<Student> students;
    if (choice == 1) {
        students = enterByHand();
    } else if (choice == 2) {
        students = enterWithRandomMarks();
    } else {
        std::cout << "File name (press Enter for Students.txt): ";
        std::string fileName;
        std::getline(std::cin, fileName);
        if (fileName.empty()) {
            fileName = "Students.txt";
        }
        students = readFile(fileName);
    }

    printStudents(students, askUseMedian());
    return 0;
}
