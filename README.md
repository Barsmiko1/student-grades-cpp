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

## Exception handling

- a file that cannot be opened or created throws `std::runtime_error`;
- a student line with a mark outside 0-10 throws `std::out_of_range`;
- a student line with too few marks throws `std::invalid_argument`;
- a menu answer that is not a number is caught from `std::stoi`
  (`std::invalid_argument` / `std::out_of_range`) and the question is
  asked again.

The errors are caught with `try` / `catch` in `main.cpp`, `Input.cpp` and
`SpeedTest.cpp`, so the program prints a message instead of crashing.

## Speed analysis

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

## Files

- `Student.h`, `Student.cpp` - the `Student` class
- `Timer.h`, `Timer.cpp` - the `Timer` class that measures time
- `Input.h`, `Input.cpp` - keyboard input and printing to the screen
- `Files.h`, `Files.cpp` - generating, reading, sorting, splitting and writing
- `SpeedTest.h`, `SpeedTest.cpp` - the speed test
- `main.cpp` - the menu
- `Students.txt` - example data file

## Releases

- **v0.1** - `Student` class, input by hand, random marks or from a file.
- **v0.2** - code split into `.h` and `.cpp` files, exception handling,
  test file generation, passed / failed split, speed analysis.
