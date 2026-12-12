# Student Management System — Data Structures (CF216)

## Project Overview
A console-based C++ application for managing student records and grades. All data structures and algorithms are implemented manually from scratch without using STL containers or built-in sorting/searching utilities.

## Team Information (Team Leader ID: 25030289)
| # | Student Name | University ID | Role | Assigned Modules |
|---|---|---|---|---|
| 1 | Adel Mohamed Galal | 25030289 | Team Leader | `main.cpp`, System Integration, `README.md` |
| 2 | Said Mohamed Said | 25030071 | Member | `Student.h`, `StudentList` (Add, Delete, Update, Display) |
| 3 | Mohamed Sami Ahmed | 25030163 | Member | `DynamicArray`, Linear Search, Binary Search |
| 4 | Zeyad Ahmed Samir | 25030036 | Member | Merge Sort (`sortByGPA`, `sortById`), `Top K` |
| 5 | Seif Eldeen Mohamed Mousa | 25030057 | Member | `Validation`, `UndoStack`, Automated Test Cases, Report & Presentation |

## Data Structures & Algorithms
1. **Singly Linked List (Head & Tail):** Primary dynamic storage for student records ($O(1)$ tail insertion).
2. **Dynamic Array (Manual):** Provides $O(1)$ random access for Binary Search ($O(\log n)$) and Top K extraction.
3. **Stack (Manual Linked Stack):** Supports LIFO Undo for Add, Delete, and Update operations in $O(1)$.
4. **Algorithms:** Linear Search $O(n)$, Binary Search $O(\log n)$, Merge Sort $O(n \log n)$, and Top K selection $O(n \log n + K)$.

## How to Compile & Run
```bash
g++ -std=c++17 main.cpp StudentList.cpp DynamicArray.cpp Validation.cpp Stack.cpp -o StudentManagementSystem
./StudentManagementSystem