# Test Cases - Elevator Request Simulator (Team 18)

Each `testN_*.txt` file has the keyboard input of one scenario (one value per line). Run it from the project folder:

```bash
g++ -std=c++11 -Wall Source_Code/main.cpp -o elevator
./elevator < Tests/test1_normal.txt
```

The output we got from every run is saved in `actual_outputs/`. All runs were also checked with AddressSanitizer / UndefinedBehaviorSanitizer: no memory errors and no leaks.

| Input file | What it tests |
|---|---|
| `test1_normal.txt` | Normal workflow: add, show queue, serve, stack, logs, BST search, full trip, sort report, summary |
| `test2_empty.txt` | Every operation when all structures are empty |
| `test3_invalid.txt` | Letters, wrong choices, out-of-range floors, duplicate floor, missing IDs |
| `test4_boundary.txt` | Already at floor, Queue full (5/5), Stack full (oldest floor dropped), BST traversals |
| `test5_integration.txt` | Cancel, change floor, serve, undo, BST search, delete log, summary |
| `test6_single_root.txt` | One request only: root-only BST |
| `test7_sorting_report.txt` | Repeated floors: search logs by floor and Insertion Sort report |

## Test table

| ID | Category | Input | Expected output | Actual output | Result | Evidence |
|---|---|---|---|---|---|---|
| T01 | Normal | Option 1: floor 7, then floor 3 | 2 requests added with IDs 1 and 2 | 'Request Added Successfully!' Request ID: 1 / Request ID: 2 | PASS | test1, Screenshot 2 |
| T02 | Normal | Option 6 | Queue shown in FIFO order with size and front | Rows ID 1 floor 7, ID 2 floor 3; 'Pending requests: 2 / 5'; 'Next to serve: Request 1 (floor 7)' | PASS | test1, Screenshot 2 |
| T03 | Normal / Integration | Option 2 (serve next) | Request 1 served: elevator 1 -> 7; added to Stack, List; BST marked served | 'Serving request 1: moving from floor 1 to floor 7'; option 12 ID 1: 'Found: Request 1 -> Floor 7 (served)' | PASS | test1, Screenshot 3 |
| T04 | Scenario 1 | Option 3 (serve all) with floor 3 waiting | All waiting requests served, trip summary printed | 'Trip finished: 1 request(s) served, from floor 7 to floor 3.' 'Floors moved in this trip: 4' | PASS | test1, Screenshot 4 |
| T05 | Normal | Option 7 after serving 7, 3, 9 | Latest floor on top (LIFO) and stack size | 'Recent served floors (latest first): 9 3 7', 'Last served floor (top): 9', 'Stack size: 3 / 5' | PASS | Screenshot 5 |
| T06 | Normal | Option 9 | All logs in served order with count | 'Request 1: moved from floor 1 to floor 7' ... 'Total logs: 2' | PASS | test1, Screenshot 7 |
| T07 | Normal | Option 10, floor 9 (served 3 times) and floor 7 (never) | Linear search counts matches | 'Floor 9 was served 3 time(s).' / 'Floor 7 was not served yet.' | PASS | test7 |
| T08 | Normal | Option 13 after 6 requests | Inorder sorted by ID; pre- and post-order printed | Inorder 1..6; Preorder 1..6; Postorder 6..1 (each with floor and status) | PASS | test4, Screenshot 8 |
| T09 | Algorithm | Option 14 after serving 3,9,5,3,9,5,9 | Floors sorted by Insertion Sort, counts and busiest floor | 'Served floors sorted: 3 3 5 5 9 9 9', 'Floor 9: served 3 time(s)', 'Busiest floor: 9' | PASS | test7, Screenshot 9 |
| T10 | Scenario 2 / Integration | Add 4, 9, 2, 6; cancel 3; serve twice; option 8 | Request 2 popped from Stack, log deleted, BST waiting, back in Queue; floor & distance restored | 'Request 2 (floor 9) was undone and is waiting again.' 'Elevator went back to floor 4.' Total floors moved 8 -> 3 | PASS | test5, Screenshot 6 |
| T11 | Update / Remove | Option 4 ID 3; option 5 ID 4 -> floor 7 | Request 3 removed from Queue and BST; request 4 changed in Queue and BST | 'Request 3 cancelled.' 'Request 4 now goes to floor 7.' Queue: 1(4), 2(9), 4(7) | PASS | test5, Screenshot 14 |
| T12 | Remove | Option 11 ID 1 (head of the list) | Head node deleted, list empty after | 'Log of request 1 deleted.' then 'No service logs yet.' | PASS | test5, Screenshot 7 |
| T13 | Empty | Options 2, 3, 4, 5, 6, 7, 8 with no data | Safe message, no crash | 'No pending requests to serve.' 'No pending requests.' 'No served floors yet.' 'Nothing to undo.' | PASS | test2, Screenshot 11 |
| T14 | Empty | Options 9, 10, 11, 12, 13, 14, 15 with no data | Safe message, summary shows zeros | 'No service logs yet.' 'Request 1 not found.' 'No requests yet.' Summary all 0 | PASS | test2, Screenshot 11 |
| T15 | Invalid data | Menu input 'abc', then 99 | Rejected, asks again, no infinite loop | 'Invalid input! Please enter a number:' then 'Invalid choice.' | PASS | test3, Screenshot 10 |
| T16 | Invalid data | Floor 0, 11 and 'xyz' | Rejected with the valid range | 'Invalid floor number! Please enter a number between 1 and 10.' / 'Invalid input! Please enter a number:' | PASS | test3, Screenshot 10 |
| T17 | Duplicate | Add floor 5 twice | Second request rejected | 'Floor 5 is already requested (Request 1).' | PASS | test3, Screenshot 10 |
| T18 | Boundary - full | Add 6 requests (capacity 5) | 6th rejected | 'Queue is Full!', 'Pending requests: 5 / 5' | PASS | test4, Screenshot 12 |
| T19 | Boundary - full | Serve 6 floors (stack capacity 5) | Oldest floor dropped, newest kept | Before: '6 5 4 3 2'; after serving 8: '8 6 5 4 3', 'Stack size: 5 / 5' | PASS | test4, Screenshot 13 |
| T20 | Boundary - single | Add 8, serve, option 13 and 12 | Root-only BST, all orders show one node | Inorder / Preorder / Postorder: 'Request ID: 1 | Floor: 8 | served'; 'Found: Request 1 -> Floor 8 (served)' | PASS | test6, Screenshot 15 |
| T21 | Missing key | Cancel 99, change 99, search 99, delete log 77 | Not-found message each time | 'Request 99 is not waiting in the queue.' 'Request 99 not found.' 'No log found for request 77.' | PASS | test3, Screenshot 10 |
| T22 | Boundary | Add floor 1 while idle at floor 1 | Rejected | 'The elevator is already at floor 1.' | PASS | test4, Screenshot 12 |
| T23 | Exit | Option 0 in every test | All memory freed, program ends | 'Goodbye!'; AddressSanitizer: 0 errors, 0 leaks | PASS | tests 1-7 |
