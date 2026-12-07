# Student Final Grade Calculator

A C++ console program that reads students' homework and exam marks,
calculates the final grade of every student, splits the students into
**passed** and **failed** and measures how fast this works with different
containers and strategies.

## Final grade formula

```
Final = 0.4 * (average or median of homework) + 0.6 * exam
```

The user chooses whether the homework part is the **average** or the
**median** of the homework marks. A student with a final grade below 5.0
has **failed**, all others have **passed**.

## Usage guide

### 1. Build with make (Unix: macOS, Linux)

```
make
```

This compiles all `.cpp` files into the program `grades`.
`make clean` deletes the program again.

### 2. Or build with CMake (any OS: Windows, macOS, Linux)

```
cmake -S . -B build
cmake --build build
```

The program is then `build/grades`. On Windows with Visual Studio use
`cmake --build build --config Release`, and the program is
`build\Release\grades.exe`.

### 3. Run the program

```
./grades
```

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

   After options 1-3 the program asks for average or median and prints the
   students sorted by name.
4. **Generate test files** - type how many homework marks each student gets.
   The program creates `test1000.txt`, `test10000.txt`, `test100000.txt`,
   `test1000000.txt` and `test10000000.txt` with students `Name1 Surname1`,
   `Name2 Surname2`, ... and random marks.
5. **Speed test** - choose the container (`std::vector`, `std::list`,
   `std::deque` or all three), the strategy (1, 2 or 3) and average or
   median. For every test file the program:
   1. reads the students and calculates their final grades;
   2. sorts them by final grade (best first);
   3. splits them into passed and failed with the chosen strategy;
   4. writes `passedN.txt` and `failedN.txt`;
   5. prints how many seconds every step took.

A typical first run: `make`, `./grades`, option **4** (5 homework marks),
then option **5** with container **4** (all three) and strategy **1**, **2**
or **3**.

## The split strategies (v1.0)

- **Strategy 1** - every student is copied into one of **two new
  containers**, `passed` or `failed`. The `students` container keeps
  everyone, so every student is stored twice.
- **Strategy 2** - only **one new container**, `failed`. Failed students
  are moved into it and removed from `students`, so at the end `students`
  holds only the passed students.

  Because the students are already sorted by grade (best first), all failed
  students are at the **end** of the container. So the loop takes them from
  the back with `back()` and `pop_back()`, which is cheap for all three
  containers. Removing students from the middle with `erase()` would be
  "painful" for `vector` and `deque`, because every student after the
  removed one has to be moved one place forward.
- **Strategy 3** - strategy 2 written with functions from `<algorithm>`:
  - `std::find_if` finds the first failed student;
  - `std::copy` copies all failed students into `failed`;
  - `erase` removes them from `students` in one call.

Algorithms used in the program: `std::sort`, `std::find_if`, `std::copy`
(and `list.sort()` for `std::list`, because `std::sort` does not work on a
list).

## Exception handling

- a file that cannot be opened or created throws `std::runtime_error`;
- a student line with a mark outside 0-10 throws `std::out_of_range`;
- a student line with too few marks throws `std::invalid_argument`;
- a menu answer that is not a number is caught from `std::stoi`
  (`std::invalid_argument` / `std::out_of_range`) and the question is
  asked again.

The errors are caught with `try` / `catch`, so the program prints a message
instead of crashing.

## Results

Test computer: Apple M3, 8 GB RAM, SSD, macOS 26.5, Apple clang 21, `-O2`.
Test files with 5 homework marks per student, final grade by average.
All times are in seconds. "Read" also includes calculating the final grades,
"Write" is writing both files.

### v0.2 - std::vector

| Students   | Read  | Sort  | Split | Write | Total  |
|-----------:|------:|------:|------:|------:|-------:|
| 1 000      | 0.001 | 0.000 | 0.000 | 0.000 | 0.002  |
| 10 000     | 0.008 | 0.001 | 0.001 | 0.002 | 0.012  |
| 100 000    | 0.069 | 0.011 | 0.006 | 0.018 | 0.104  |
| 1 000 000  | 0.747 | 0.115 | 0.076 | 0.198 | 1.136  |
| 10 000 000 | 8.355 | 1.258 | 1.374 | 2.239 | 13.225 |

- 10 times more students take about 10 times more time;
- reading the file is the slowest step (more than half of the time),
  because every line has to be turned from text into numbers.

### v0.25 - vector, list and deque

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

- reading and writing take about the same time with every container,
  because that time is spent working with the files;
- `std::list` is the slowest for big files: sorting takes about 5 times
  longer. A list keeps every student in a separate place in memory, so the
  computer has to jump around the memory a lot;
- `std::deque` is a little faster than `std::vector` when adding students,
  because a vector sometimes has to move all its students to a bigger
  place in memory, and a deque only adds a new block.

### v1.0 - strategies 1, 2 and 3

Every container and strategy was run as a separate program run.

Total time for 10 000 000 students:

| Strategy                  | vector | list   | deque  |
|---------------------------|-------:|-------:|-------:|
| 1 - two new containers    | 15.932 | 20.613 | 12.654 |
| 2 - one new container     | 13.444 | 29.818 | 11.367 |
| 3 - strategy 2, algorithm | 13.022 | 21.265 | 11.185 |

Only the split step for 10 000 000 students:

| Strategy                  | vector | list  | deque |
|---------------------------|-------:|------:|------:|
| 1 - two new containers    | 1.438  | 2.475 | 0.958 |
| 2 - one new container     | 0.443  | 9.108 | 0.140 |
| 3 - strategy 2, algorithm | 0.490  | 2.193 | 0.476 |

Total time for 1 000 000 students:

| Strategy                  | vector | list  | deque |
|---------------------------|-------:|------:|------:|
| 1 - two new containers    | 1.103  | 1.386 | 0.995 |
| 2 - one new container     | 1.051  | 1.364 | 1.007 |
| 3 - strategy 2, algorithm | 1.033  | 1.471 | 1.000 |

Peak memory of the whole run in MB (measured with `/usr/bin/time -l`,
the biggest file decides it):

| Strategy                  | vector | list | deque |
|---------------------------|-------:|-----:|------:|
| 1 - two new containers    | 1850   | 1951 | 1481  |
| 2 - one new container     | 1503   | 1492 | 1162  |
| 3 - strategy 2, algorithm | 1335   | 1710 | 1157  |

What the numbers show:

- **Is strategy 1 really worse for memory? Yes.** For every container
  strategy 1 used more memory than strategy 2, because every student is
  stored twice. The difference is smaller than "two times", because macOS
  compresses memory that is not used at the moment.
- **Strategy 2 splits faster** than strategy 1 with `vector` and `deque`:
  it copies only the failed students (about 40%), strategy 1 copies all of
  them.
- **The fastest container and strategy is `std::deque` with strategy 2**
  (11.4 s for 10 000 000 students, split in 0.14 s).
- **`std::list` is the slowest** with every strategy, mostly because of
  sorting. On a computer with 8 GB the list results also jump a lot between
  runs (for example the split step of strategy 2), because 10 000 000 list
  elements use a lot of memory and the system starts to compress it.
- **Algorithms vs. a simple loop (strategy 3 vs. strategy 2):** the
  total time is almost the same. The code with algorithms is shorter (three
  lines), but the split step with `deque` was even a little slower, because
  `std::find_if` starts searching from the **beginning** and walks over all
  the passed students first, while the loop of strategy 2 starts from the
  **end**, where the failed students are.
- For 1 000 000 students and less all strategies are almost the same; the
  difference only becomes visible with 10 000 000 students.

## Files

- `Student.h`, `Student.cpp` - the `Student` class
- `Timer.h`, `Timer.cpp` - the `Timer` class that measures time
- `Input.h`, `Input.cpp` - keyboard input and printing to the screen
- `Files.h`, `Files.cpp` - generating, reading and writing files
- `Split.h`, `Split.cpp` - sorting and the three split strategies
- `SpeedTest.h`, `SpeedTest.cpp` - the speed test for each container
- `main.cpp` - the menu
- `Students.txt` - example data file
- `Makefile` - build with `make` (Unix)
- `CMakeLists.txt` - build with CMake (any OS)

Functions that work with containers exist three times - one version for
`vector`, one for `list` and one for `deque` (function overloading).

## Releases

- **v0.1** - `Student` class (rule of three, `>>` and `<<` operators),
  input by hand, random marks or from a file, average or median.
- **v0.2** - code split into `.h` and `.cpp` files, exception handling,
  generation of five test files, passed / failed split, speed analysis
  with `std::vector`.
- **v0.25** - the same program with `std::vector`, `std::list` and
  `std::deque`, speed comparison of the three containers.
- **v1.0** - two split strategies (and strategy 2 with `<algorithm>`),
  menu to choose container and strategy, speed and memory comparison,
  `CMakeLists.txt`, full usage guide.
