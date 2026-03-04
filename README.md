# Smart AI-Powered Student Attendance and Risk Assessment System

A comprehensive C++ application leveraging Object-Oriented Programming (OOP) and the Standard Template Library (STL) to track student attendance and assess failure risk using an ML-style algorithm.

## Features
- **Student Database**: Add, Search, and Update student information.
- **Attendance Management**: Mark daily attendance for all students or individuals.
- **AI-Based Risk Assessment**: Automatically calculates a risk score based on:
  - Attendance Percentage
  - Missed Classes
  - Consecutive Absent Days
- **Risk Classification**: Classifies students into Safe (>= 80%), Warning (65% – 79%), and High Risk (< 65%) based on the risk score algorithm.
- **Persistent Storage**: Data is saved to `data/students.csv` across program executions.
- **Reporting & Dashboard**: Generate categorized reports or view system summaries.
- **Admin Configuration**: Securely tweak the ML-style algorithm weights (Password: `admin123`).

## File Structure
```
attendance_system/
│
├── include/              # Header files (.h)
│   ├── AttendanceManager.h
│   ├── FileManager.h
│   ├── RiskAnalyzer.h
│   └── Student.h
│
├── src/                  # Implementation files (.cpp)
│   ├── AttendanceManager.cpp
│   ├── FileManager.cpp
│   ├── RiskAnalyzer.cpp
│   ├── Student.cpp
│   └── main.cpp
│
├── data/                 # Data directory (auto-generated)
│   ├── students.csv      # Persistent student records
│   └── config.txt        # Algorithm weights config
│
├── Makefile              # Build script for standard environments
└── README.md             # This file
```

## How to Compile
You need a C++ compiler that supports C++17 (e.g., `g++` from MinGW on Windows).

### Method 1: Using g++ directly (Terminal)
Navigate to the `attendance_system` directory and run:
```bash
# Create bin and data directories (if they don't exist)
mkdir bin
mkdir data

# Compile the source code
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o bin/attendance_system.exe
```

### Method 2: Using Makefile
If you have `make` installed:
```bash
make
```

## How to Run
After compiling, simply execute the generated binary file:
```bash
./bin/attendance_system.exe
```

## How to Use
1. The application will present a numeric menu. 
2. **Start by adding a new student** (Option 1).
3. **Mark attendance** (Option 4 or 5) to see the system calculate risk.
4. View the dashboard (Option 9) or reports (Option 6 & 7) to see the AI classifications in action.
5. Exit the system safely using Option `0`. This ensures all data is saved to `data/students.csv`.

**Admin Mode**: Access Option `10` to change the ML weights. The default password is `admin123`.

## Sample Dataset
The system generates `students.csv` in the `data/` folder automatically. You can also manually open `data/students.csv` in Excel or Numbers to view the database directly.
