#include <iostream>
using namespace std;

struct Request
{
    int requestID;
    int floorNumber;
};

// Project Constants
const int MAX_FLOORS = 10;
const int MAX_REQUESTS = 5;   // the elevator can keep 5 pending calls
const int MAX_STACK = 5;      // we keep only the last 5 served floors

int currentFloor = 1;         // the elevator starts at floor 1
int nextRequestID = 1;
int totalFloorsMoved = 0;


// =====================================================
// INPUT: read a number safely (letters are rejected)
// =====================================================
int readNumber()
{
    int x;
    cin >> x;

    while (cin.fail())
    {
        if (cin.eof())
        {
            return 0;
        }

        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter a number: ";
        cin >> x;
    }

    return x;
}


// =====================================================
// 1) QUEUE (circular array): pending floor calls
// =====================================================
int front = -1;
int rear = -1;
Request requests[MAX_REQUESTS];

bool isEmpty()
{
    return front == -1;
}

bool isFull()
{
    return (rear + 1) % MAX_REQUESTS == front;
}

int queueSize()
{
    if (isEmpty())
    {
        return 0;
    }

    return (rear - front + MAX_REQUESTS) % MAX_REQUESTS + 1;
}

// puts a request at the rear of the queue
bool addToQueue(Request r)
{
    if (isFull())
    {
        cout << "Queue is Full!\n";
        return false;
    }

    if (isEmpty())
    {
        front = 0;
        rear = 0;
    }
    else
    {
        rear = (rear + 1) % MAX_REQUESTS;
    }

    requests[rear] = r;
    return true;
}

Request dequeue()
{
    if (isEmpty())
    {
        cout << "Queue is Empty!\n";
        return Request{-1, -1};
    }

    Request servedRequest = requests[front];

    if (front == rear)
    {
        front = -1;
        rear = -1;
    }
    else
    {
        front = (front + 1) % MAX_REQUESTS;
    }

    return servedRequest;
}

Request peek()
{
    if (isEmpty())
    {
        return Request{-1, -1};
    }

    return requests[front];
}

// linear search: returns the request ID waiting for this floor, or -1
int findFloorInQueue(int floor)
{
    if (isEmpty())
    {
        return -1;
    }

    int temp = front;

    while (true)
    {
        if (requests[temp].floorNumber == floor)
        {
            return requests[temp].requestID;
        }

        if (temp == rear)
        {
            break;
        }

        temp = (temp + 1) % MAX_REQUESTS;
    }

    return -1;
}

// linear search: returns true if this request ID is waiting in the queue
bool findIDInQueue(int id)
{
    if (isEmpty())
    {
        return false;
    }

    int temp = front;

    while (true)
    {
        if (requests[temp].requestID == id)
        {
            return true;
        }

        if (temp == rear)
        {
            break;
        }

        temp = (temp + 1) % MAX_REQUESTS;
    }

    return false;
}

// removes one request from the middle of the queue and keeps the order
// (we take every request out and put it back, except the cancelled one)
bool removeFromQueue(int id)
{
    if (!findIDInQueue(id))
    {
        return false;
    }

    int n = queueSize();

    for (int i = 0; i < n; i++)
    {
        Request r = dequeue();

        if (r.requestID != id)
        {
            addToQueue(r);
        }
    }

    return true;
}

// changes the floor of a waiting request
void changeFloorInQueue(int id, int newFloor)
{
    int temp = front;

    while (true)
    {
        if (requests[temp].requestID == id)
        {
            requests[temp].floorNumber = newFloor;
            return;
        }

        if (temp == rear)
        {
            break;
        }

        temp = (temp + 1) % MAX_REQUESTS;
    }
}

void display()
{
    if (isEmpty())
    {
        cout << "No pending requests.\n";
        return;
    }

    int temp = front;

    while (true)
    {
        cout << "Request ID: " << requests[temp].requestID
             << " | Floor: " << requests[temp].floorNumber << endl;

        if (temp == rear)
        {
            break;
        }

        temp = (temp + 1) % MAX_REQUESTS;
    }

    cout << "Pending requests: " << queueSize() << " / " << MAX_REQUESTS << endl;
    cout << "Next to serve: Request " << peek().requestID
         << " (floor " << peek().floorNumber << ")\n";
}


// =====================================================
// 2) STACK (array): recent served floors
// =====================================================
Request stackArr[MAX_STACK];
int top = -1;

bool isStackEmpty()
{
    return top == -1;
}

bool isStackFull()
{
    return top == MAX_STACK - 1;
}

int stackSize()
{
    return top + 1;
}

void push(Request r)
{
    if (isStackFull())
    {
        // stack is full: remove the oldest floor (bottom) to make room
        for (int i = 0; i < MAX_STACK - 1; i++)
        {
            stackArr[i] = stackArr[i + 1];
        }
        top--;
    }

    top++;
    stackArr[top] = r;
}

Request pop()
{
    if (isStackEmpty())
    {
        return Request{-1, -1};
    }

    Request r = stackArr[top];
    top--;
    return r;
}

Request peekStack()
{
    if (isStackEmpty())
    {
        return Request{-1, -1};
    }

    return stackArr[top];
}

void displayStack()
{
    if (isStackEmpty())
    {
        cout << "No served floors yet.\n";
        return;
    }

    cout << "Recent served floors (latest first): ";
    for (int i = top; i >= 0; i--)
    {
        cout << stackArr[i].floorNumber << " ";
    }
    cout << endl;

    cout << "Last served floor (top): " << peekStack().floorNumber << endl;
    cout << "Stack size: " << stackSize() << " / " << MAX_STACK << endl;
}


// =====================================================
// 3) LINKED LIST: floor service logs
// =====================================================
struct LogNode
{
    int requestID;
    int fromFloor;
    int toFloor;
    LogNode* next;
};

LogNode* head = NULL;
LogNode* tail = NULL;

void addLog(int id, int from, int to)
{
    LogNode* newNode = new LogNode;
    newNode->requestID = id;
    newNode->fromFloor = from;
    newNode->toFloor = to;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}

int countLogs()
{
    int count = 0;
    LogNode* temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

// linear search: returns the log of this request, or NULL
LogNode* findLog(int id)
{
    LogNode* temp = head;

    while (temp != NULL)
    {
        if (temp->requestID == id)
        {
            return temp;
        }
        temp = temp->next;
    }

    return NULL;
}

// deletes the log of this request (head, middle or tail)
bool deleteLog(int id)
{
    LogNode* current = head;
    LogNode* previous = NULL;

    while (current != NULL && current->requestID != id)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
    {
        return false;
    }

    if (previous == NULL)
    {
        head = current->next;
    }
    else
    {
        previous->next = current->next;
    }

    if (current == tail)
    {
        tail = previous;
    }

    delete current;
    return true;
}

void searchLogsByFloor(int floor)
{
    int found = 0;
    LogNode* temp = head;

    while (temp != NULL)
    {
        if (temp->toFloor == floor)
        {
            cout << "Request " << temp->requestID << ": moved from floor "
                 << temp->fromFloor << " to floor " << temp->toFloor << endl;
            found++;
        }
        temp = temp->next;
    }

    if (found == 0)
    {
        cout << "Floor " << floor << " was not served yet.\n";
    }
    else
    {
        cout << "Floor " << floor << " was served " << found << " time(s).\n";
    }
}

void displayLogs()
{
    if (head == NULL)
    {
        cout << "No service logs yet.\n";
        return;
    }

    LogNode* temp = head;
    while (temp != NULL)
    {
        cout << "Request " << temp->requestID << ": moved from floor "
             << temp->fromFloor << " to floor " << temp->toFloor << endl;
        temp = temp->next;
    }

    cout << "Total logs: " << countLogs() << endl;
}

void deleteAllLogs()
{
    while (head != NULL)
    {
        LogNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = NULL;
}


// =====================================================
// 4) BST: request lookup by number
// =====================================================
struct BSTNode
{
    int requestID;
    int floorNumber;
    bool served;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* root = NULL;

BSTNode* searchNode(BSTNode* node, int id)
{
    while (node != NULL)
    {
        if (id == node->requestID)
        {
            return node;
        }
        else if (id < node->requestID)
        {
            node = node->left;
        }
        else
        {
            node = node->right;
        }
    }

    return NULL;
}

BSTNode* insertBST(BSTNode* node, int id, int floor)
{
    if (node == NULL)
    {
        BSTNode* newNode = new BSTNode;
        newNode->requestID = id;
        newNode->floorNumber = floor;
        newNode->served = false;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (id < node->requestID)
    {
        node->left = insertBST(node->left, id, floor);
    }
    else if (id > node->requestID)
    {
        node->right = insertBST(node->right, id, floor);
    }
    else
    {
        cout << "Request " << id << " already exists (duplicate ID not added).\n";
    }

    return node;
}

BSTNode* findMin(BSTNode* node)
{
    while (node->left != NULL)
    {
        node = node->left;
    }
    return node;
}

BSTNode* deleteBST(BSTNode* node, int id)
{
    if (node == NULL)
    {
        return NULL;
    }

    if (id < node->requestID)
    {
        node->left = deleteBST(node->left, id);
    }
    else if (id > node->requestID)
    {
        node->right = deleteBST(node->right, id);
    }
    else
    {
        // case 1 and 2: no child or one child
        if (node->left == NULL)
        {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == NULL)
        {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }

        // case 3: two children -> take the smallest node on the right
        BSTNode* minNode = findMin(node->right);
        node->requestID = minNode->requestID;
        node->floorNumber = minNode->floorNumber;
        node->served = minNode->served;
        node->right = deleteBST(node->right, minNode->requestID);
    }

    return node;
}

void searchBST(int id)
{
    BSTNode* result = searchNode(root, id);

    if (result == NULL)
    {
        cout << "Request " << id << " not found.\n";
        return;
    }

    cout << "Found: Request " << result->requestID
         << " -> Floor " << result->floorNumber;

    if (result->served)
    {
        cout << " (served)\n";
    }
    else
    {
        cout << " (still waiting)\n";
    }
}

void printNode(BSTNode* node)
{
    cout << "Request ID: " << node->requestID << " | Floor: " << node->floorNumber;

    if (node->served)
    {
        cout << " | served\n";
    }
    else
    {
        cout << " | waiting\n";
    }
}

void inorder(BSTNode* node)
{
    if (node == NULL)
    {
        return;
    }

    inorder(node->left);
    printNode(node);
    inorder(node->right);
}

void preorder(BSTNode* node)
{
    if (node == NULL)
    {
        return;
    }

    printNode(node);
    preorder(node->left);
    preorder(node->right);
}

void postorder(BSTNode* node)
{
    if (node == NULL)
    {
        return;
    }

    postorder(node->left);
    postorder(node->right);
    printNode(node);
}

int countBST(BSTNode* node)
{
    if (node == NULL)
    {
        return 0;
    }

    return 1 + countBST(node->left) + countBST(node->right);
}

void deleteAllBST(BSTNode* node)
{
    if (node == NULL)
    {
        return;
    }

    deleteAllBST(node->left);
    deleteAllBST(node->right);
    delete node;
}


// =====================================================
// 5) INSERTION SORT: served floors report
// =====================================================
void insertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

void floorReport()
{
    int n = countLogs();

    if (n == 0)
    {
        cout << "No service logs yet.\n";
        return;
    }

    // copy the served floors from the linked list into an array
    int* floors = new int[n];
    LogNode* temp = head;
    for (int i = 0; i < n; i++)
    {
        floors[i] = temp->toFloor;
        temp = temp->next;
    }

    insertionSort(floors, n);

    cout << "Served floors sorted: ";
    for (int i = 0; i < n; i++)
    {
        cout << floors[i] << " ";
    }
    cout << endl;

    // after sorting, equal floors are next to each other, so we can count them
    int busiestFloor = floors[0];
    int busiestCount = 0;
    int i = 0;

    while (i < n)
    {
        int j = i;
        while (j < n && floors[j] == floors[i])
        {
            j++;
        }

        cout << "Floor " << floors[i] << ": served " << (j - i) << " time(s)\n";

        if (j - i > busiestCount)
        {
            busiestCount = j - i;
            busiestFloor = floors[i];
        }

        i = j;
    }

    cout << "Busiest floor: " << busiestFloor << endl;

    delete[] floors;
}


// =====================================================
// ELEVATOR OPERATIONS (they use more than one structure)
// =====================================================
void addRequest(int floor)
{
    if (floor < 1 || floor > MAX_FLOORS)
    {
        cout << "Invalid floor number! Please enter a number between 1 and " << MAX_FLOORS << ".\n";
        return;
    }

    if (isEmpty() && floor == currentFloor)
    {
        cout << "The elevator is already at floor " << floor << ".\n";
        return;
    }

    int waitingID = findFloorInQueue(floor);
    if (waitingID != -1)
    {
        cout << "Floor " << floor << " is already requested (Request " << waitingID << ").\n";
        return;
    }

    Request r = Request{nextRequestID, floor};

    if (addToQueue(r))                                  // queue
    {
        root = insertBST(root, r.requestID, r.floorNumber);   // BST
        cout << "Request Added Successfully!\n";
        cout << "Request ID: " << nextRequestID << endl;
        nextRequestID++;
    }
}

void serveRequest()
{
    if (isEmpty())
    {
        cout << "No pending requests to serve.\n";
        return;
    }

    Request r = dequeue();                              // queue

    cout << "Serving request " << r.requestID << ": moving from floor "
         << currentFloor << " to floor " << r.floorNumber << endl;

    addLog(r.requestID, currentFloor, r.floorNumber);  // linked list
    push(r);                                           // stack

    BSTNode* node = searchNode(root, r.requestID);     // BST
    if (node != NULL)
    {
        node->served = true;
    }

    if (r.floorNumber > currentFloor)
    {
        totalFloorsMoved += r.floorNumber - currentFloor;
    }
    else
    {
        totalFloorsMoved += currentFloor - r.floorNumber;
    }

    currentFloor = r.floorNumber;
}

// scenario 1: serve all waiting requests in one trip
void serveAll()
{
    if (isEmpty())
    {
        cout << "No pending requests to serve.\n";
        return;
    }

    int startFloor = currentFloor;
    int movedBefore = totalFloorsMoved;
    int served = 0;

    while (!isEmpty())
    {
        serveRequest();
        served++;
    }

    cout << "Trip finished: " << served << " request(s) served, from floor "
         << startFloor << " to floor " << currentFloor << ".\n";
    cout << "Floors moved in this trip: " << totalFloorsMoved - movedBefore << endl;
}

void cancelRequest(int id)
{
    if (removeFromQueue(id))                           // queue
    {
        root = deleteBST(root, id);                    // BST
        cout << "Request " << id << " cancelled.\n";
    }
    else
    {
        cout << "Request " << id << " is not waiting in the queue.\n";
    }
}

void changeRequestFloor(int id, int newFloor)
{
    if (!findIDInQueue(id))
    {
        cout << "Request " << id << " is not waiting in the queue.\n";
        return;
    }

    if (newFloor < 1 || newFloor > MAX_FLOORS)
    {
        cout << "Invalid floor number! Please enter a number between 1 and " << MAX_FLOORS << ".\n";
        return;
    }

    int waitingID = findFloorInQueue(newFloor);
    if (waitingID != -1 && waitingID != id)
    {
        cout << "Floor " << newFloor << " is already requested (Request " << waitingID << ").\n";
        return;
    }

    changeFloorInQueue(id, newFloor);                  // queue

    BSTNode* node = searchNode(root, id);              // BST
    if (node != NULL)
    {
        node->floorNumber = newFloor;
    }

    cout << "Request " << id << " now goes to floor " << newFloor << ".\n";
}

// scenario 2: undo the last served request (LIFO)
void undoLastServed()
{
    if (isStackEmpty())
    {
        cout << "Nothing to undo.\n";
        return;
    }

    if (isFull())
    {
        cout << "Queue is full, cannot undo now.\n";
        return;
    }

    Request r = pop();                                 // stack

    LogNode* log = findLog(r.requestID);               // linked list
    if (log != NULL)
    {
        if (log->toFloor > log->fromFloor)
        {
            totalFloorsMoved -= log->toFloor - log->fromFloor;
        }
        else
        {
            totalFloorsMoved -= log->fromFloor - log->toFloor;
        }

        currentFloor = log->fromFloor;
        deleteLog(r.requestID);
    }
    else if (!isStackEmpty())
    {
        currentFloor = peekStack().floorNumber;
    }
    else
    {
        currentFloor = 1;
    }

    BSTNode* node = searchNode(root, r.requestID);     // BST
    if (node != NULL)
    {
        node->served = false;
    }

    addToQueue(r);                                     // queue

    cout << "Request " << r.requestID << " (floor " << r.floorNumber
         << ") was undone and is waiting again.\n";
    cout << "Elevator went back to floor " << currentFloor << ".\n";
}

void showSummary()
{
    cout << "Current floor: " << currentFloor << endl;
    cout << "Pending requests (Queue): " << queueSize() << " / " << MAX_REQUESTS << endl;
    cout << "Recent floors (Stack): " << stackSize() << " / " << MAX_STACK << endl;
    cout << "Service logs (Linked List): " << countLogs() << endl;
    cout << "All requests (BST): " << countBST(root) << endl;
    cout << "Total floors moved: " << totalFloorsMoved << endl;
}


// =====================================================
// MAIN
// =====================================================
int main()
{
    int choice;

    do
    {
        cout << "\n===== Elevator Request Simulator =====\n";
        cout << "Elevator is at floor " << currentFloor << endl;
        cout << "1.  Add floor request\n";
        cout << "2.  Serve next request\n";
        cout << "3.  Serve all requests (full trip)\n";
        cout << "4.  Cancel a request\n";
        cout << "5.  Change floor of a request\n";
        cout << "6.  Show pending requests (Queue)\n";
        cout << "7.  Show recent served floors (Stack)\n";
        cout << "8.  Undo last served request (Stack)\n";
        cout << "9.  Show service logs (Linked List)\n";
        cout << "10. Search logs by floor (Linked List)\n";
        cout << "11. Delete a service log (Linked List)\n";
        cout << "12. Search request by number (BST)\n";
        cout << "13. Show all requests (BST in/pre/post order)\n";
        cout << "14. Served floors report (Insertion Sort)\n";
        cout << "15. Show summary\n";
        cout << "0.  Exit\n";
        cout << "Choice: ";
        choice = readNumber();

        if (choice == 1)
        {
            cout << "Enter floor number: ";
            addRequest(readNumber());
        }
        else if (choice == 2)
        {
            serveRequest();
        }
        else if (choice == 3)
        {
            serveAll();
        }
        else if (choice == 4)
        {
            cout << "Enter request id: ";
            cancelRequest(readNumber());
        }
        else if (choice == 5)
        {
            cout << "Enter request id: ";
            int id = readNumber();
            cout << "Enter new floor number: ";
            int floor = readNumber();
            changeRequestFloor(id, floor);
        }
        else if (choice == 6)
        {
            display();
        }
        else if (choice == 7)
        {
            displayStack();
        }
        else if (choice == 8)
        {
            undoLastServed();
        }
        else if (choice == 9)
        {
            displayLogs();
        }
        else if (choice == 10)
        {
            cout << "Enter floor number: ";
            searchLogsByFloor(readNumber());
        }
        else if (choice == 11)
        {
            cout << "Enter request id: ";
            int id = readNumber();
            if (deleteLog(id))
            {
                cout << "Log of request " << id << " deleted.\n";
            }
            else
            {
                cout << "No log found for request " << id << ".\n";
            }
        }
        else if (choice == 12)
        {
            cout << "Enter request id: ";
            searchBST(readNumber());
        }
        else if (choice == 13)
        {
            if (root == NULL)
            {
                cout << "No requests yet.\n";
            }
            else
            {
                cout << "-- Inorder (sorted by ID) --\n";
                inorder(root);
                cout << "-- Preorder --\n";
                preorder(root);
                cout << "-- Postorder --\n";
                postorder(root);
            }
        }
        else if (choice == 14)
        {
            floorReport();
        }
        else if (choice == 15)
        {
            showSummary();
        }
        else if (choice != 0)
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    deleteAllLogs();
    deleteAllBST(root);

    cout << "Goodbye!\n";
    return 0;
}
