#ifndef SPEEDTEST_H
#define SPEEDTEST_H

#include <string>

void generateTestFiles(int homeworkCount);
void testVector(int studentCount, int strategy, bool useMedian);
void testList(int studentCount, int strategy, bool useMedian);
void testDeque(int studentCount, int strategy, bool useMedian);
void runSpeedTest(int containerChoice, int strategy, bool useMedian);

#endif
