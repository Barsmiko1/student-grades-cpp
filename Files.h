#ifndef FILES_H
#define FILES_H

#include <deque>
#include <list>
#include <string>
#include <vector>

#include "Student.h"

void generateFile(std::string fileName, int studentCount, int homeworkCount);

void readFile(std::string fileName, std::vector<Student>& students);
void readFile(std::string fileName, std::list<Student>& students);
void readFile(std::string fileName, std::deque<Student>& students);

void writeFile(std::string fileName, const std::vector<Student>& students);
void writeFile(std::string fileName, const std::list<Student>& students);
void writeFile(std::string fileName, const std::deque<Student>& students);

#endif
