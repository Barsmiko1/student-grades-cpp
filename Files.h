#ifndef FILES_H
#define FILES_H

#include <deque>
#include <list>
#include <string>
#include <vector>

#include "Student.h"

void generateFile(std::string fileName, int studentCount, int homeworkCount);
bool compareByGrade(const Student& a, const Student& b);

void readFile(std::string fileName, std::vector<Student>& students);
void writeFile(std::string fileName, const std::vector<Student>& students);
void sortByGrade(std::vector<Student>& students);
void splitStudents(const std::vector<Student>& students, std::vector<Student>& passed, std::vector<Student>& failed);

void readFile(std::string fileName, std::list<Student>& students);
void writeFile(std::string fileName, const std::list<Student>& students);
void sortByGrade(std::list<Student>& students);
void splitStudents(const std::list<Student>& students, std::list<Student>& passed, std::list<Student>& failed);

void readFile(std::string fileName, std::deque<Student>& students);
void writeFile(std::string fileName, const std::deque<Student>& students);
void sortByGrade(std::deque<Student>& students);
void splitStudents(const std::deque<Student>& students, std::deque<Student>& passed, std::deque<Student>& failed);

#endif
