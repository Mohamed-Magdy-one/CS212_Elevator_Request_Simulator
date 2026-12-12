# Elevator Request Simulator – CS212 Data Structures (Project 40)

**Misr University for Science & Technology (MUST)** – CS212 Data Structures course project  
**Registered Practical Section:** CRN 7240 | **Team Number:** 18

A C++ console program that simulates one elevator in a 10-floor building. It uses four data structures that we wrote ourselves:

| Data structure | Job in the project |
|---|---|
| **Queue** (circular array, size 5) | Pending floor calls, served first-come-first-served (FIFO) |
| **Stack** (array, size 5) | Recent served floors (latest first) and **undo** of the last served request (LIFO) |
| **Singly Linked List** (head + tail) | Floor service logs: every trip from floor A to floor B |
| **Binary Search Tree** (key = request ID) | Find any request by its number and see if it is waiting or served |
| **Insertion Sort** + Linear Search | Sorted report of served floors and the busiest floor |

No STL containers are used. The only library included is `<iostream>`.

## Team Members

| # | Name | University ID | Part |
|---|---|---|---|
| 1 | Mohamed Magdy (Team Leader) | 200079010 | Menu, input validation, joining the structures, README & report |
| 2 | Shehab Gad | 200038536 | Queue |
| 3 | Youssef Mohamed | 200067718 | Stack + undo, screenshots |
| 4 | Ahmed Emam | 200079690 | Linked List + Insertion Sort |
| 5 | Yasser Walid | 200077037 | BST, complexity analysis, tests |

## Setup

1. Install a C++ compiler if you do not have one:
   - Windows: Code::Blocks (the "mingw-setup" version, which includes the g++ compiler), Dev-C++, or Visual Studio.
   - Linux / macOS: g++ or clang++ (usually already installed).
2. Download this repository: click **Code → Download ZIP** on GitHub and extract it, or run  
   `git clone https://github.com/Mohamed-Magdy-one/CS212_Elevator_Request_Simulator.git`
3. No other libraries or files are needed. The whole program is in `Source_Code/main.cpp`.

## How to Compile

You need any C++ compiler (g++, clang++, or Visual Studio / Code::Blocks / Dev-C++).

```bash
cd Source_Code
g++ -std=c++11 -Wall main.cpp -o elevator
```

In an IDE: create an empty console project, add `Source_Code/main.cpp`, then build.

## How to Run

```bash
./elevator          # Linux / macOS
elevator.exe        # Windows
```

Type the number of an option and press Enter. The menu appears again after every operation. Choose `0` to exit.

## Menu

```
===== Elevator Request Simulator =====
Elevator is at floor 1
1.  Add floor request
2.  Serve next request
3.  Serve all requests (full trip)
4.  Cancel a request
5.  Change floor of a request
6.  Show pending requests (Queue)
7.  Show recent served floors (Stack)
8.  Undo last served request (Stack)
9.  Show service logs (Linked List)
10. Search logs by floor (Linked List)
11. Delete a service log (Linked List)
12. Search request by number (BST)
13. Show all requests (BST in/pre/post order)
14. Served floors report (Insertion Sort)
15. Show summary
0.  Exit
```

## Sample Input / Output

```
Choice: 1
Enter floor number: 7
Request Added Successfully!
Request ID: 1

Choice: 2
Serving request 1: moving from floor 1 to floor 7

Choice: 7
Recent served floors (latest first): 7
Last served floor (top): 7
Stack size: 1 / 5

Choice: 12
Enter request id: 1
Found: Request 1 -> Floor 7 (served)
```

## How the Structures Work Together

| Operation | Structures |
|---|---|
| Add request | Queue (enqueue) + BST (insert, waiting) |
| Serve request | Queue (dequeue) → Linked List (add log) → Stack (push) → BST (marked served) |
| Cancel request | Queue (remove) + BST (delete) |
| Change floor | Queue + BST |
| Undo last served | Stack (pop) → Linked List (delete log) → BST (marked waiting) → Queue (enqueue again) |

**Scenario 1 – Full trip (option 3):** serves all waiting requests and prints how many floors the elevator moved.  
**Scenario 2 – Undo (option 8):** the last served request goes back to the queue and the elevator returns to the floor it came from.

## Input Validation

- Letters instead of numbers are rejected and the program asks again (no crash, no infinite loop).
- Floors must be between 1 and 10.
- A floor that is already waiting cannot be requested twice; a duplicate ID is never added to the BST.
- Requesting the floor the elevator is already at (when nothing is waiting) is rejected.
- Queue full (5 / 5) is reported; when the stack is full the oldest floor is dropped.
- Every operation on an empty structure prints a clear message.

## Tests

The `Tests/` folder has 7 input files. Run one like this (from the project folder):

```bash
g++ -std=c++11 -Wall Source_Code/main.cpp -o elevator
./elevator < Tests/test1_normal.txt
```

`Tests/actual_outputs/` has the output of every run and `Tests/test_cases.md` has the full test table (23 tests, all pass).

## Folder Structure

```
CS212_Elevator_Request_Simulator/
├── README.md
├── Source_Code/
│   └── main.cpp
├── Report/
│   ├── Project_Report.docx
│   └── Project_Report.pdf
├── Screenshots/          (16 screenshots of the running program)
└── Tests/
    ├── test1_normal.txt ... test7_sorting_report.txt
    ├── test_cases.md
    └── actual_outputs/
```

## Known Limitation

Request IDs are given in order (1, 2, 3, ...), so the BST becomes skewed (every node goes to the right) and search becomes O(n) instead of O(log n). An AVL tree would fix this. Requests are also served in FIFO order, which is fair but not always the shortest route.
