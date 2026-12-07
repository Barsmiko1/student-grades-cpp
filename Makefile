CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

SOURCES = main.cpp Student.cpp Timer.cpp Input.cpp Files.cpp Split.cpp SpeedTest.cpp

grades: $(SOURCES) *.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o grades

clean:
	rm -f grades
