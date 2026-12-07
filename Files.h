#ifndef FILES_H
#define FILES_H

#include <string>
#include <vector>

#include "Student.h"

void generateFile(std::string fileName, int studentCount, int homeworkCount);
void readFile(std::string fileName, std::vector<Student>& students);
void writeFile(std::string fileName, const std::vector<Student>& students);
bool compareByGrade(const Student& a, const Student& b);
void sortByGrade(std::vector<Student>& students);
void splitStudents(const std::vector<Student>& students, std::vector<Student>& passed, std::vector<Student>& failed);

#endif
