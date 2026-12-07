# Student Final Grade Calculator

A C++ console program that reads students' homework and exam marks and
calculates the final grade of every student.

## Final grade formula

```
Final = 0.4 * (average or median of homework) + 0.6 * exam
```

The user chooses whether the homework part is the **average** or the
**median** of the homework marks.

## Build and run

```
make
./grades
```

Without `make`:
`g++ -std=c++17 -O2 main.cpp Student.cpp Timer.cpp Input.cpp Files.cpp SpeedTest.cpp -o grades`

## How to use

```
What do you want to do?
  1 - type students and marks by hand
  2 - type students and get random marks
  3 - read students from a file
  4 - generate the five test files
  5 - split the test files into passed and failed and measure the time
  0 - exit
```

1. **By hand** - type one student per line: `Name Surname HW1 HW2 ... Exam`.
   The last number is always the exam. An empty line finishes the list.
2. **Random marks** - type how many homework marks each student gets, then
   type only `Name Surname` for each student. Marks are random from 1 to 10.
3. **From a file** - type the file name or press Enter for `Students.txt`.
4. **Generate test files** - creates `test1000.txt`, `test10000.txt`,
   `test100000.txt`, `test1000000.txt` and `test10000000.txt` with students
   `Name1 Surname1`, `Name2 Surname2`, ... and random marks.
5. **Speed test** - for every test file the program:
   1. reads the students and calculates their final grades;
   2. sorts them by final grade (best first);
   3. splits them into two groups: **passed** (final >= 5.0) and
      **failed** (final < 5.0);
   4. writes the groups to `passedN.txt` and `failedN.txt`;
   5. prints how many seconds every step took.

   First the program asks which container should hold the students:
   `std::vector`, `std::list`, `std::deque` or all three.

## Exception handling

- a file that cannot be opened or created throws `std::runtime_error`;
- a student line with a mark outside 0-10 throws `std::out_of_range`;
- a student line with too few marks throws `std::invalid_argument`;
- a menu answer that is not a number is caught from `std::stoi`
  (`std::invalid_argument` / `std::out_of_range`) and the question is
  asked again.

The errors are caught with `try` / `catch` in `main.cpp`, `Input.cpp` and
`SpeedTest.cpp`, so the program prints a message instead of crashing.

## Speed analysis (v0.2)

Five test files, 5 homework marks per student, final grade by average,
`std::vector`. Time in seconds:

| Students   | Read  | Sort  | Split | Write | Total  |
|-----------:|------:|------:|------:|------:|-------:|
| 1 000      | 0.001 | 0.000 | 0.000 | 0.000 | 0.002  |
| 10 000     | 0.008 | 0.001 | 0.001 | 0.002 | 0.012  |
| 100 000    | 0.069 | 0.011 | 0.006 | 0.018 | 0.104  |
| 1 000 000  | 0.747 | 0.115 | 0.076 | 0.198 | 1.136  |
| 10 000 000 | 8.355 | 1.258 | 1.374 | 2.239 | 13.225 |

"Read" also includes calculating the final grades. "Write" is writing both
files. Generating the files is not counted (10 000 000 students took 3.8 s).

Test computer: Apple M3, 8 GB RAM, SSD, macOS 26.5, Apple clang 21, `-O2`.

What the numbers show:

- 10 times more students take about 10 times more time;
- reading the file is the slowest step (more than half of the time),
  because every line has to be turned from text into numbers.

## Speed analysis of the containers (v0.25)

The same five files and the same steps with `std::vector`, `std::list`
and `std::deque`. Time in seconds:

Total time:

| Students   | vector | list   | deque  |
|-----------:|-------:|-------:|-------:|
| 1 000      | 0.002  | 0.001  | 0.001  |
| 10 000     | 0.013  | 0.010  | 0.010  |
| 100 000    | 0.112  | 0.103  | 0.102  |
| 1 000 000  | 1.133  | 1.369  | 1.005  |
| 10 000 000 | 13.481 | 20.343 | 12.039 |

Every step for 10 000 000 students:

| Container | Read  | Sort  | Split | Write | Total  |
|-----------|------:|------:|------:|------:|-------:|
| vector    | 8.714 | 1.394 | 1.471 | 1.903 | 13.481 |
| list      | 7.601 | 7.415 | 3.412 | 1.914 | 20.343 |
| deque     | 7.595 | 1.297 | 1.073 | 2.074 | 12.039 |

What the numbers show:

- reading and writing take about the same time with every container,
  because that time is spent working with the files;
- for small files all three containers are almost the same;
- `std::list` is the slowest for big files: sorting takes about 5 times
  longer. A list keeps every student in a separate place in memory, so the
  computer has to jump around the memory a lot. A list also cannot use
  `std::sort`, so it uses its own `list.sort()`;
- `std::deque` is a little faster than `std::vector` when adding students,
  because a vector sometimes has to move all its students to a bigger
  place in memory, and a deque only adds a new block.

## Files

- `Student.h`, `Student.cpp` - the `Student` class
- `Timer.h`, `Timer.cpp` - the `Timer` class that measures time
- `Input.h`, `Input.cpp` - keyboard input and printing to the screen
- `Files.h`, `Files.cpp` - generating, reading, sorting, splitting and writing
  (one version of every function for `vector`, `list` and `deque`)
- `SpeedTest.h`, `SpeedTest.cpp` - the speed test for each container
- `main.cpp` - the menu
- `Students.txt` - example data file

## Releases

- **v0.1** - `Student` class, input by hand, random marks or from a file.
- **v0.2** - code split into `.h` and `.cpp` files, exception handling,
  test file generation, passed / failed split, speed analysis.
- **v0.25** - the same program with `std::vector`, `std::list` and
  `std::deque`, speed comparison of the three containers.
