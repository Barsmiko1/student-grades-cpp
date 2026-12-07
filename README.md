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

Without `make`: `g++ -std=c++17 -O2 main.cpp -o grades`

## How to use

```
How do you want to give the results?
  1 - type students and marks by hand
  2 - type students and get random marks
  3 - read students from a file
```

1. **By hand** - type one student per line: `Name Surname HW1 HW2 ... Exam`.
   The number of homework marks can be different for every student.
   The last number is always the exam. An empty line finishes the list.
2. **Random marks** - type how many homework marks each student gets, then
   type only `Name Surname` for each student. Marks are random from 1 to 10.
3. **From a file** - type the file name or press Enter for `Students.txt`.
   The first line of the file is a header, every other line is one student.

After that the program asks for average or median and prints the students
sorted by name:

```
Name           Surname        Final (Avg.)
------------------------------------------
Anna           Brown          5.60
John           Smith          9.00
```

## Files

- `main.cpp` - the `Student` class and the whole program
- `Students.txt` - example data file
- `Makefile` - build instructions

## Releases

- **v0.1** - `Student` class (rule of three, `>>` and `<<` operators),
  input by hand, random marks or from a file, average or median.
