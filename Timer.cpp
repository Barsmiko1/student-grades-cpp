#include "Timer.h"

Timer::Timer() {
    start = std::chrono::high_resolution_clock::now();
}

void Timer::reset() {
    start = std::chrono::high_resolution_clock::now();
}

double Timer::elapsed() const {
    std::chrono::duration<double> difference = std::chrono::high_resolution_clock::now() - start;
    return difference.count();
}
