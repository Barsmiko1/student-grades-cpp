#ifndef SPLIT_H
#define SPLIT_H

#include <deque>
#include <list>
#include <vector>

#include "Student.h"

bool compareByGrade(const Student& a, const Student& b);
bool isFailed(const Student& student);

void sortByGrade(std::vector<Student>& students);
void sortByGrade(std::list<Student>& students);
void sortByGrade(std::deque<Student>& students);

void splitStrategy1(const std::vector<Student>& students, std::vector<Student>& passed, std::vector<Student>& failed);
void splitStrategy1(const std::list<Student>& students, std::list<Student>& passed, std::list<Student>& failed);
void splitStrategy1(const std::deque<Student>& students, std::deque<Student>& passed, std::deque<Student>& failed);

void splitStrategy2(std::vector<Student>& students, std::vector<Student>& failed);
void splitStrategy2(std::list<Student>& students, std::list<Student>& failed);
void splitStrategy2(std::deque<Student>& students, std::deque<Student>& failed);

void splitWithAlgorithms(std::vector<Student>& students, std::vector<Student>& failed);
void splitWithAlgorithms(std::list<Student>& students, std::list<Student>& failed);
void splitWithAlgorithms(std::deque<Student>& students, std::deque<Student>& failed);

#endif
