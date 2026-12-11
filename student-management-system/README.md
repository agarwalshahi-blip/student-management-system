# Student Management System
A C++17 console project by Shahi Garg demonstrating classes, CRUD, validation and persistent file storage.

## Run in VS Code
Install a C++ compiler (GCC/MinGW-w64), open this folder and run in the terminal:
```sh
g++ -std=c++17 main.cpp -o student_manager
```
Windows PowerShell: `./student_manager.exe` (or `./student_manager` on Linux/macOS).

## Features
Add, list, search, update and delete records by unique roll number. Marks range from 0 to 100. Grades are calculated automatically (passing threshold 40). Statistics show average and pass/fail counts. Data is stored in `students.txt` in the working directory. Use fictional records only.

## Interview preparation
- Why a class? StudentManager encapsulates records and operations.
- What is CRUD? Create, read, update, delete.
- Why file handling? Records persist across restarts.
- Search complexity? Linear, O(n).
- Limitations? Local single-user text storage, no database or authentication; file writes are not crash-atomic.
