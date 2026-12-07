#ifndef INPUT_H
#define INPUT_H

#include <string>
#include <vector>

#include "Student.h"

int readNumber(std::string question, int min, int max);
bool askUseMedian();
std::vector<Student> enterByHand();
std::vector<Student> enterWithRandomMarks();
bool compareByName(const Student& a, const Student& b);
void printStudents(std::vector<Student>& students, bool useMedian);

#endif
