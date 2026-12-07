CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

grades: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o grades

clean:
	rm -f grades
