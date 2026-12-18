// DSA ASSIGNMENT 3 - Library Book Request System (U = 8)
// Queue, Priority Queue, Deque (linked lists) + Linear/Binary Search
// No STL containers used.
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------- Personalized parameters (Roll No F24-0678) ----------
const string FULL_NAME = "M Usmanbadar";
const string ROLL_NO   = "F24-0678";
const int RR = 78, T = 7, U = 8;
const int N = 8 + (RR % 5);          // 11 records
const int MAXREC = 20;

struct Record {
    string id, name, book;
    int priority;
    Record() : priority(0) {}
};

void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(t, sizeof(t), "%I:%M:%S %p", lt);
    cout << "========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name : " << FULL_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NO << "\n";
    cout << "Date         : " << d << "\n";
    cout << "Time         : " << t << "\n";
    cout << "========================================================\n";
}

string twoDigit(int x) { return (x < 10 ? "0" : "") + to_string(x); }

void showRecord(const Record& r) {
    cout << "[" << r.id << " | " << r.name << " | Book: " << r.book
         << " | Priority " << r.priority << "]";
}

// Generate N records using the assignment formulas
void generateRecords(Record rec[]) {
    string names[12] = {FULL_NAME, "Ali Raza", "Sana Khan", "Hamza Tariq", "Ayesha Noor",
                        "Bilal Ahmed", "Fatima Zahra", "Usman Ghani", "Hira Malik",
                        "Zain Abbas", "Maryam Iqbal", "Kamran Shah"};
    string books[12] = {"Data Structures in C++", "Operating Systems Concepts", "Database System Concepts",
                        "Computer Networks", "Discrete Mathematics", "Algorithms Unlocked",
                        "Clean Code", "Digital Logic Design", "Software Engineering",
                        "Artificial Intelligence", "Calculus Vol 1", "Linear Algebra"};
    for (int k = 1; k <= N; k++) {
        Record& r = rec[k - 1];
        r.id = to_string(RR) + twoDigit(k);
        r.name = names[k - 1];
        r.book = books[k - 1];
        r.priority = ((k * (U + 2) + T) % 3) + 1;
    }
}

Record makeVIP() {
    Record v;
    v.id = to_string(RR) + "99";
    v.name = "Dr. Rashid Mehmood (Head Librarian Request)";
    v.book = "Research Journal Archive";
    v.priority = 1;
    return v;
}

// ======================= PART 1: QUEUE =======================
struct Node {
    Record data;
    Node* next;
    Node(const Record& r) : data(r), next(nullptr) {}
};

class LinkedQueue {
    Node *head, *tail;
    int count;
public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedQueue() { Record t; while (dequeue(t, false)); }
    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }
    void enqueue(const Record& r) {
        Node* n = new Node(r);
        if (!tail) head = tail = n; else { tail->next = n; tail = n; }
        count++;
    }
    bool dequeue(Record& out, bool verbose = true) {
        if (!head) {
            if (verbose) cout << "  >> Queue UNDERFLOW: queue is empty, cannot dequeue!\n";
            return false;
        }
        Node* t = head;
        out = t->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete t;
        count--;
        return true;
    }
    bool front(Record& out) const { if (!head) return false; out = head->data; return true; }
    bool rear(Record& out) const { if (!tail) return false; out = tail->data; return true; }
    void display() const {
        if (!head) { cout << "  (queue is empty)\n"; return; }
        cout << "  FRONT -> ";
        for (Node* c = head; c; c = c->next) {
            cout << c->data.id << "(P" << c->data.priority << ") -> ";
        }
        cout << "NULL  (REAR)\n";
        for (Node* c = head; c; c = c->next) { cout << "    "; showRecord(c->data); cout << "\n"; }
    }
    void status() const {
        Record f, r;
        if (front(f)) { cout << "  Front: "; showRecord(f); cout << "\n"; } else cout << "  Front: none\n";
        if (rear(r))  { cout << "  Rear : "; showRecord(r); cout << "\n"; } else cout << "  Rear : none\n";
        cout << "  Queue size: " << count << "\n";
    }
};

void part1(Record rec[]) {
    cout << "\n===== PART 1: QUEUE USING SINGLY LINKED LIST =====\n";
    LinkedQueue q;
    cout << "Enqueue all " << N << " records in original order:\n";
    for (int i = 0; i < N; i++) { q.enqueue(rec[i]); cout << "  enqueue -> " << rec[i].id << "\n"; }
    cout << "\nComplete queue:\n";
    q.display();
    Record out;
    for (int i = 1; i <= 3; i++) {
        cout << "\nDequeue #" << i << ":\n";
        if (q.dequeue(out)) { cout << "  Removed: "; showRecord(out); cout << "\n"; }
        q.status();
    }
    cout << "\nDequeuing all remaining records until queue becomes empty...\n";
    while (!q.isEmpty()) q.dequeue(out);
    cout << "Queue empty? " << (q.isEmpty() ? "YES" : "NO") << ", size = " << q.size() << "\n";
    cout << "Attempting dequeue on empty queue:\n";
    q.dequeue(out);
}

// ======================= PART 2: PRIORITY QUEUE =======================
class PriorityQueueLL {
    Node* head;
public:
    PriorityQueueLL() : head(nullptr) {}
    ~PriorityQueueLL() { while (head) { Node* t = head; head = head->next; delete t; } }
    bool isEmpty() const { return head == nullptr; }
    // Sorted insert. Equal priority: new node goes AFTER existing nodes with the
    // same priority (<=), so earlier arrival is served first (stable / FIFO).
    void insert(const Record& r) {
        Node* n = new Node(r);
        if (!head || r.priority < head->data.priority) { n->next = head; head = n; return; }
        Node* c = head;
        while (c->next && c->next->data.priority <= r.priority) c = c->next;
        n->next = c->next;
        c->next = n;
    }
    bool serve(Record& out) {
        if (!head) return false;
        Node* t = head; out = t->data; head = head->next; delete t; return true;
    }
    void display() const {
        cout << "  HEAD -> ";
        for (Node* c = head; c; c = c->next) cout << "[" << c->data.id << ", P" << c->data.priority << "] -> ";
        cout << "NULL\n";
    }
};

void part2(Record rec[]) {
    cout << "\n===== PART 2: PRIORITY QUEUE (SORTED LINKED LIST) =====\n";
    PriorityQueueLL pq;
    for (int i = 0; i < N; i++) {
        cout << "Insert " << rec[i].id << " (Priority " << rec[i].priority << ")\n";
        pq.insert(rec[i]);
        pq.display();
    }
    cout << "\nServing all records one at a time:\n";
    Record out;
    int order = 1;
    string line = "";
    while (pq.serve(out)) {
        cout << "  Serve #" << order++ << ": "; showRecord(out); cout << "\n";
        line += out.id + " ";
    }
    cout << "\nFinal serving order: " << line << "\n";
}

// ======================= PART 3: DEQUE =======================
struct DNode {
    Record data;
    DNode *prev, *next;
    DNode(const Record& r) : data(r), prev(nullptr), next(nullptr) {}
};

class Deque {
    DNode *head, *tail;
    int count;
public:
    Deque() : head(nullptr), tail(nullptr), count(0) {}
    ~Deque() { while (head) { DNode* t = head; head = head->next; delete t; } }
    void insertFront(const Record& r) {
        DNode* n = new DNode(r);
        if (!head) head = tail = n; else { n->next = head; head->prev = n; head = n; }
        count++;
    }
    void insertRear(const Record& r) {
        DNode* n = new DNode(r);
        if (!tail) head = tail = n; else { n->prev = tail; tail->next = n; tail = n; }
        count++;
    }
    bool deleteFront(Record& out) {
        if (!head) { cout << "  Deque underflow!\n"; return false; }
        DNode* t = head; out = t->data; head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete t; count--; return true;
    }
    bool deleteRear(Record& out) {
        if (!tail) { cout << "  Deque underflow!\n"; return false; }
        DNode* t = tail; out = t->data; tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t; count--; return true;
    }
    void display() const {
        cout << "  FRONT <-> ";
        for (DNode* c = head; c; c = c->next) cout << c->data.id << " <-> ";
        cout << "REAR   (size = " << count << ")\n";
    }
};

void part3(Record rec[]) {
    cout << "\n===== PART 3: DEQUE (DOUBLY LINKED LIST) =====\n";
    Deque dq;
    for (int i = 0; i < N; i++) {
        cout << "insertRear(" << rec[i].id << ")\n";
        dq.insertRear(rec[i]);
        dq.display();
    }
    Record vip = makeVIP();
    cout << "\ninsertFront VIP record " << vip.id << " (Priority 1)\n";
    dq.insertFront(vip);
    dq.display();
    Record out;
    cout << "\ndeleteRear (most recently arrived original record)\n";
    dq.deleteRear(out);
    cout << "  Removed: " << out.id << "\n";
    dq.display();
    cout << "\ndeleteFront (VIP served)\n";
    dq.deleteFront(out);
    cout << "  Removed: " << out.id << "\n";
    dq.display();
    cout << "\ninsertFront(" << rec[N - 1].id << ") again to show front insertion\n";
    dq.insertFront(rec[N - 1]);
    dq.display();
}

// ======================= PART 4: SEARCHING =======================
void linearSearch(Record a[], int n, const string& key) {
    int comparisons = 0;
    int pos = -1;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (a[i].id == key) { pos = i; break; }
    }
    cout << "  Linear search for " << key << ": "
         << (pos >= 0 ? "FOUND at index " + to_string(pos) : string("NOT FOUND"))
         << " | Comparisons = " << comparisons << "\n";
}

void binarySearch(Record a[], int n, const string& key) {
    int low = 0, high = n - 1, comparisons = 0, pos = -1, iter = 1;
    cout << "  Binary search for " << key << ":\n";
    while (low <= high) {
        int mid = (low + high) / 2;
        cout << "    Iteration " << iter++ << ": low=" << low << " mid=" << mid << " high=" << high
             << "  (a[mid]=" << a[mid].id << ")\n";
        comparisons++;
        if (a[mid].id == key) { pos = mid; break; }
        else if (a[mid].id < key) low = mid + 1;
        else high = mid - 1;
    }
    cout << "  Result: " << (pos >= 0 ? "FOUND at index " + to_string(pos) : string("NOT FOUND"))
         << " | Comparisons = " << comparisons << "\n";
}

void part4(Record rec[]) {
    cout << "\n===== PART 4: SEARCHING =====\n";
    int target = (RR % N) + 1;
    string existing;
    existing = to_string(RR) + twoDigit(target);
    string missing = to_string(RR) + "00";
    cout << "N = " << N << ", (RR mod N) + 1 = " << target << "\n";
    cout << "Existing SearchID = " << existing << ", MissingID = " << missing << "\n";

    Record a[MAXREC];
    for (int i = 0; i < N; i++) a[i] = rec[i];

    cout << "\n-- A. Linear Search (unsorted array) --\n";
    linearSearch(a, N, existing);
    linearSearch(a, N, missing);

    // insertion sort by ID (own implementation)
    for (int i = 1; i < N; i++) {
        Record key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].id > key.id) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
    cout << "\nArray sorted by Record ID: ";
    for (int i = 0; i < N; i++) cout << a[i].id << " ";
    cout << "\n\n-- B. Binary Search (sorted array) --\n";
    binarySearch(a, N, existing);
    binarySearch(a, N, missing);
}

// ======================= MAIN =======================
int main() {
    printBanner();
    cout << "System: Library Book Request System (U = 8)\n";
    cout << "RR = " << RR << ", T = " << T << ", U = " << U << ", N = " << N << "\n";

    Record rec[MAXREC];
    generateRecords(rec);
    cout << "\nGenerated Records:\n";
    for (int i = 0; i < N; i++) { cout << "  "; showRecord(rec[i]); cout << "\n"; }
    Record vip = makeVIP();
    cout << "  VIP: "; showRecord(vip); cout << "\n";

    int ch;
    do {
        cout << "\n----------- MAIN MENU -----------\n"
             << "1. Part 1 - Queue (Linked List)\n"
             << "2. Part 2 - Priority Queue (Sorted Linked List)\n"
             << "3. Part 3 - Deque\n"
             << "4. Part 4 - Linear & Binary Search\n"
             << "5. Run all parts\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> ch)) break;
        switch (ch) {
            case 1: part1(rec); break;
            case 2: part2(rec); break;
            case 3: part3(rec); break;
            case 4: part4(rec); break;
            case 5: part1(rec); part2(rec); part3(rec); part4(rec); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
