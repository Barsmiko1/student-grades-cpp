#ifndef SPEEDTEST_H
#define SPEEDTEST_H

#include <string>

void generateTestFiles(int homeworkCount);
void testVector(int studentCount, bool useMedian);
void testList(int studentCount, bool useMedian);
void testDeque(int studentCount, bool useMedian);
void runSpeedTest(int containerChoice, bool useMedian);

#endif
