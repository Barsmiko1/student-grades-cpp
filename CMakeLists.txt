cmake_minimum_required(VERSION 3.10)
project(StudentGrades)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(grades
    main.cpp
    Student.cpp
    Timer.cpp
    Input.cpp
    Files.cpp
    Split.cpp
    SpeedTest.cpp
)
