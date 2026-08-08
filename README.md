# Attendance & Leave Planner

A console-based C++ application for managing attendance records for multiple students and analyzing attendance against a required percentage threshold.

The project was built to solve a practical student problem: keeping track of subject-wise attendance and determining how many classes can be missed while maintaining the required attendance percentage.

## Features

* Add and remove multiple students
* Assign multiple subjects to each student
* Mark individual classes as Present or Absent
* View subject-wise attendance
* Calculate current attendance percentage
* Configure a required attendance threshold
* Calculate the number of classes that can be missed while maintaining the required attendance
* Calculate the number of consecutive classes required to recover when attendance falls below the threshold
* Store attendance data locally using file handling
* Automatically load saved data when the application starts

## Example

Suppose a student has:

```text
Classes Conducted : 40
Classes Attended  : 32
Required Attendance: 75%
```

The application calculates:

```text
Current Attendance : 80%
```

and determines how many additional classes can be missed while keeping attendance at or above the required threshold.

If attendance falls below the required percentage, the application calculates how many consecutive classes need to be attended to reach the target.

## Technology Stack

* **Language:** C++
* **Standard:** C++17
* **Concepts:** Object-Oriented Programming, STL, File Handling
* **Data Structure:** `vector`
* **Storage:** Local text file
* **Interface:** Console / Command Line

## C++ Concepts Practiced

This project applies several core C++ concepts:

* Classes and objects
* Encapsulation
* Constructors
* Member functions
* Access specifiers
* `const` member functions
* References
* `vector`
* Strings
* Loops and conditionals
* Searching
* File input/output
* Type conversion
* Mathematical calculations
* Basic data persistence

## Project Architecture

The application is organized around three main classes:

```text
AttendanceTracker
        |
        v
     Student
        |
        v
     Subject
```

### Subject

Stores attendance information for an individual subject:

```text
Subject
├── Name
├── Classes Conducted
├── Classes Attended
└── Required Attendance %
```

### Student

Stores information about an individual student:

```text
Student
├── Student ID
├── Name
└── Subjects
```

Each student can have multiple subjects.

### AttendanceTracker

Acts as the main application manager.

It handles:

* Student management
* Subject management
* Attendance updates
* Attendance analysis
* Saving data
* Loading data
* Main menu

## Data Structure

The application uses nested vectors:

```cpp
vector<Student> students;
```

Each `Student` contains:

```cpp
vector<Subject> subjects;
```

This allows the application to represent multiple students with multiple subjects.

Conceptually:

```text
Students
│
├── Naman
│   ├── Data Structures
│   ├── Mathematics
│   └── DBMS
│
├── Student 2
│   ├── Data Structures
│   └── Mathematics
│
└── Student 3
    └── Data Structures
```

## Attendance Calculation

Current attendance is calculated using:

```text
Attendance % =
(Classes Attended / Classes Conducted) × 100
```

To determine the maximum number of additional classes that can be missed while maintaining the required percentage, the application solves:

```text
Attended / (Conducted + x) >= Required Percentage
```

where `x` represents additional missed classes.

When attendance is below the required percentage, the application calculates the number of consecutive classes that need to be attended to reach the target.

## Data Persistence

The application uses a local text file instead of a database.

The file:

```text
attendance_data.txt
```

is automatically created when data is saved.

The application:

1. Loads existing data when it starts.
2. Updates the in-memory data during execution.
3. Saves changes after important operations.
4. Saves all data before exiting.

The data file is excluded from version control because it contains local user data.

## Project Structure

```text
Attendance-Planner/
│
├── main.cpp
├── README.md
├── .gitignore
└── attendance_data.txt    # Generated locally, not committed
```

## How to Run

### Clone the repository

```bash
git clone git@github.com:Explicit-bot/Attendance-Planner.git
```

### Enter the project directory

```bash
cd Attendance-Planner
```

### Compile

Using `g++`:

```bash
g++ -std=c++17 main.cpp -o attendance
```

### Run

On macOS/Linux:

```bash
./attendance
```

On Windows:

```bash
attendance.exe
```

## Sample Menu

```text
========================================
       ATTENDANCE & LEAVE PLANNER
========================================

1. Add Student
2. View Students
3. Remove Student
4. Add Subject
5. Remove Subject
6. Mark Attendance
7. View Student Attendance
8. Attendance Analysis
9. Exit
```

## Current Limitations

The current version intentionally keeps the application simple.

* Console-based interface
* Local file storage
* No database
* No authentication
* No cloud synchronization
* Attendance is entered manually
* No graphical interface

## Future Improvements

Possible future improvements include:

* Attendance history by date
* Configurable attendance thresholds per subject
* CSV report generation
* Improved command-line interface
* Database integration
* Graphical user interface
* Login and user management
* Cloud synchronization
* Joint leave planning for multiple students

## Learning Objective

This project was developed as a practical way to strengthen C++ programming by applying object-oriented programming, STL containers, file handling, and mathematical problem solving to a real-world student use case.

## Author

**Naman Mishra**

B.Tech Computer Science and Engineering
IIIT Sonepat

