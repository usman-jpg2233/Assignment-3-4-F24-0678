// DSA ASSIGNMENT 4 - University/City Information and Navigation System
// Hashing, BST, Graph (BFS/DFS), Dijkstra with own Min-Heap, Topological Sort
// No STL containers used.
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------- Personalized parameters (Roll No F24-0678) ----------
const string FULL_NAME = "M Usmanbadar";
const string ROLL_NO   = "F24-0678";
const int RR = 78, T = 7, U = 8;
const int M = 11 + (RR % 5);        // hash table size = 14
const int START = RR % 7;           // 1
const int DEST  = (RR + 3) % 7;     // 4
const double INF = 1e9;

void printBanner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(t, sizeof(t), "%I:%M:%S %p", lt);
    cout << "========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 4\n";
    cout << "Student Name : " << FULL_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NO << "\n";
    cout << "Date         : " << d << "\n";
    cout << "Time         : " << t << "\n";
    cout << "========================================================\n";
}

void showParams() {
    cout << "\nPersonalized parameters: RR=" << RR << ", T=" << T << ", U=" << U << "\n";
    cout << "Hash table size m = 11 + (" << RR << " mod 5) = " << M << "\n";
    cout << "Start vertex = " << RR << " mod 7 = " << START << "\n";
    cout << "Destination vertex = (" << RR << " + 3) mod 7 = " << DEST << "\n";
}

// ======================= PART 1: HASHING =======================
const int NKEYS = 10;
string keys[NKEYS] = {
    "Home of M Usmanbadar", "University of Haripur", "DHQ Hospital Haripur",
    "Haripur Bus Stand", "Haripur Railway Station", "Haripur Main Bazaar",
    "Haripur Public Library", "Sports Complex Haripur",
    "Hazara Motorway Interchange", "Khalabat Township Park"
};

int asciiSum(const string& s) { int sum = 0; for (size_t i = 0; i < s.size(); i++) sum += (unsigned char)s[i]; return sum; }
int hashFn(const string& s) { return (asciiSum(s) + RR) % M; }

struct HNode { string key; HNode* next; HNode(const string& k) : key(k), next(nullptr) {} };

class ChainTable {
    HNode* table[20];
    int stored, collisions;
public:
    ChainTable() : stored(0), collisions(0) { for (int i = 0; i < 20; i++) table[i] = nullptr; }
    ~ChainTable() { for (int i = 0; i < M; i++) while (table[i]) { HNode* t = table[i]; table[i] = t->next; delete t; } }
    void insert(const string& k) {
        int h = hashFn(k);
        HNode* n = new HNode(k);
        if (table[h]) { collisions++; cout << "  COLLISION: \"" << k << "\" -> index " << h << " (chain already has keys)\n"; }
        if (!table[h]) table[h] = n;
        else { HNode* c = table[h]; while (c->next) c = c->next; c->next = n; }
        stored++;
    }
    bool search(const string& k) {
        int h = hashFn(k); int steps = 0;
        for (HNode* c = table[h]; c; c = c->next) { steps++; if (c->key == k) { cout << "  FOUND \"" << k << "\" at index " << h << " (nodes checked: " << steps << ")\n"; return true; } }
        cout << "  NOT FOUND \"" << k << "\" (index " << h << ", nodes checked: " << steps << ")\n";
        return false;
    }
    bool remove(const string& k) {
        int h = hashFn(k);
        HNode *c = table[h], *p = nullptr;
        while (c && c->key != k) { p = c; c = c->next; }
        if (!c) { cout << "  Key not found, nothing deleted.\n"; return false; }
        if (p) p->next = c->next; else table[h] = c->next;
        delete c; stored--;
        cout << "  Deleted \"" << k << "\" from index " << h << "\n";
        return true;
    }
    void display() const {
        for (int i = 0; i < M; i++) {
            cout << "  [" << (i < 10 ? " " : "") << i << "] ";
            if (!table[i]) cout << "empty";
            for (HNode* c = table[i]; c; c = c->next) cout << "\"" << c->key << "\" -> ";
            if (table[i]) cout << "NULL";
            cout << "\n";
        }
    }
    int getCollisions() const { return collisions; }
    void loadFactor() const { cout << "  Load Factor = " << stored << " / " << M << " = " << (double)stored / M << "\n"; }
};

class ProbeTable {
    string slot[20];
    bool used[20];
    int collisions;
public:
    ProbeTable() : collisions(0) { for (int i = 0; i < 20; i++) used[i] = false; }
    void insert(const string& k) {
        int h = hashFn(k), idx = h, probes = 0;
        while (used[idx]) {
            collisions++;
            cout << "  COLLISION: \"" << k << "\" home index " << h << " -> position " << idx << " occupied, probing next\n";
            idx = (idx + 1) % M;
            if (++probes >= M) { cout << "  Table full!\n"; return; }
        }
        slot[idx] = k; used[idx] = true;
        cout << "  Inserted \"" << k << "\" (hash " << h << ") at position " << idx << "\n";
    }
    void display() const {
        for (int i = 0; i < M; i++) {
            cout << "  [" << (i < 10 ? " " : "") << i << "] " << (used[i] ? "\"" + slot[i] + "\" (hash " + to_string(hashFn(slot[i])) + ")" : string("EMPTY")) << "\n";
        }
    }
    int getCollisions() const { return collisions; }
};

void part1() {
    cout << "\n===== PART 1: HASH TABLE =====\n";
    cout << "Table size m = " << M << ", h(key) = (ASCII Sum + " << RR << ") mod " << M << "\n\n";
    cout << "Key calculations:\n";
    for (int i = 0; i < NKEYS; i++)
        cout << "  " << i + 1 << ". \"" << keys[i] << "\" ASCII sum = " << asciiSum(keys[i])
             << ", (" << asciiSum(keys[i]) << " + " << RR << ") mod " << M << " = " << hashFn(keys[i]) << "\n";

    cout << "\n--- B. Separate Chaining ---\n";
    ChainTable ct;
    for (int i = 0; i < NKEYS; i++) ct.insert(keys[i]);
    cout << "\nComplete hash table (chaining):\n";
    ct.display();
    cout << "Total chaining collisions: " << ct.getCollisions() << "\n";
    cout << "\nSearch existing key:\n"; ct.search("DHQ Hospital Haripur");
    cout << "Search non-existing key:\n"; ct.search("Haripur Zoo");
    cout << "\nDelete \"Haripur Bus Stand\":\n"; ct.remove("Haripur Bus Stand");
    cout << "Updated table:\n"; ct.display();
    ct.loadFactor();

    cout << "\n--- C. Linear Probing ---\n";
    ProbeTable pt;
    for (int i = 0; i < NKEYS; i++) pt.insert(keys[i]);
    cout << "\nComplete hash table (linear probing):\n";
    pt.display();
    cout << "Total linear probing collisions: " << pt.getCollisions() << "\n";
    cout << "\nComparison: chaining collisions = " << ct.getCollisions()
         << ", linear probing collisions = " << pt.getCollisions() << "\n";
}

// ======================= PART 2: BST =======================
struct BNode { int key; BNode *left, *right; BNode(int k) : key(k), left(nullptr), right(nullptr) {} };

BNode* bstInsert(BNode* r, int k) {
    if (!r) return new BNode(k);
    if (k < r->key) r->left = bstInsert(r->left, k);
    else if (k > r->key) r->right = bstInsert(r->right, k);
    return r;
}
BNode* bstMin(BNode* r) { while (r && r->left) r = r->left; return r; }
BNode* bstMax(BNode* r) { while (r && r->right) r = r->right; return r; }
BNode* bstDelete(BNode* r, int k) {
    if (!r) return nullptr;
    if (k < r->key) r->left = bstDelete(r->left, k);
    else if (k > r->key) r->right = bstDelete(r->right, k);
    else {
        if (!r->left) { BNode* t = r->right; delete r; return t; }
        if (!r->right) { BNode* t = r->left; delete r; return t; }
        BNode* s = bstMin(r->right);          // inorder successor
        r->key = s->key;
        r->right = bstDelete(r->right, s->key);
    }
    return r;
}
bool bstSearch(BNode* r, int k, int& steps) {
    while (r) { steps++; if (k == r->key) return true; r = (k < r->key) ? r->left : r->right; }
    return false;
}
int bstHeight(BNode* r) {
    if (!r) return -1;
    int l = bstHeight(r->left), rt = bstHeight(r->right);
    return 1 + (l > rt ? l : rt);
}
void inorder(BNode* r)   { if (r) { inorder(r->left);  cout << r->key << " "; inorder(r->right); } }
void preorder(BNode* r)  { if (r) { cout << r->key << " "; preorder(r->left); preorder(r->right); } }
void postorder(BNode* r) { if (r) { postorder(r->left); postorder(r->right); cout << r->key << " "; } }
// Sideways print: right subtree on top, root at left
void printTree(BNode* r, int depth, string label) {
    if (!r) return;
    printTree(r->right, depth + 1, "(R)");
    for (int i = 0; i < depth; i++) cout << "      ";
    cout << label << " " << r->key << "\n";
    printTree(r->left, depth + 1, "(L)");
}
void freeTree(BNode* r) { if (r) { freeTree(r->left); freeTree(r->right); delete r; } }

void part2() {
    cout << "\n===== PART 2: BINARY SEARCH TREE =====\n";
    int k[10];
    cout << "Generated keys: key_i = (" << RR << " + 13*i) mod 100\n";
    for (int i = 0; i < 10; i++) {
        k[i] = (RR + 13 * i) % 100;
        cout << "  key_" << i << " = (" << RR << " + " << 13 * i << ") mod 100 = " << k[i] << "\n";
    }
    BNode* root = nullptr;
    cout << "\nInserting in order i = 0..9: ";
    for (int i = 0; i < 10; i++) { root = bstInsert(root, k[i]); cout << k[i] << " "; }
    cout << "\n\nBST structure (rotate head left; top = right children):\n";
    printTree(root, 0, "(ROOT)");
    cout << "\nInorder   : "; inorder(root);
    cout << "\nPreorder  : "; preorder(root);
    cout << "\nPostorder : "; postorder(root);
    cout << "\n\nHeight (edges) = " << bstHeight(root) << "\n";
    cout << "Smallest key = " << bstMin(root)->key << ", Largest key = " << bstMax(root)->key << "\n";
    int steps = 0;
    bool f = bstSearch(root, k[5], steps);
    cout << "Search key_5 = " << k[5] << ": " << (f ? "FOUND" : "NOT FOUND") << " (nodes visited: " << steps << ")\n";
    cout << "\nDeleting root node key_0 = " << k[0] << " (inorder successor replacement)\n";
    root = bstDelete(root, k[0]);
    cout << "Updated BST:\n";
    printTree(root, 0, "(ROOT)");
    cout << "Inorder after deletion: "; inorder(root);
    cout << "\nNew root = " << root->key << ", new height = " << bstHeight(root) << "\n";
    freeTree(root);
}

// ======================= PART 3: GRAPH =======================
const int V = 7;
string locName[V] = {
    "University of Haripur", "DHQ Hospital Haripur", "Haripur Bus Stand",
    "Haripur Railway Station", "Haripur Main Bazaar", "Haripur Public Library",
    "Sports Complex Haripur"
};

struct Edge { int to; double w; Edge* next; };
Edge* adj[V];

bool hasEdge(int a, int b) { for (Edge* e = adj[a]; e; e = e->next) if (e->to == b) return true; return false; }

// insert keeping the neighbour list sorted alphabetically by location name
void insertSorted(int a, int b, double w) {
    Edge* n = new Edge{b, w, nullptr};
    if (!adj[a] || locName[b] < locName[adj[a]->to]) { n->next = adj[a]; adj[a] = n; return; }
    Edge* c = adj[a];
    while (c->next && locName[c->next->to] < locName[b]) c = c->next;
    n->next = c->next; c->next = n;
}
void addRoad(int a, int b, double w) {
    if (a == b) { cout << "Self-loop rejected.\n"; return; }
    if (hasEdge(a, b)) { cout << "Duplicate road rejected: " << a << "-" << b << "\n"; return; }
    if (w <= 0) { cout << "Non-positive weight rejected.\n"; return; }
    insertSorted(a, b, w);
    insertSorted(b, a, w);
}

// NOTE: Distances are sample values (driving mode). Replace with YOUR Google Maps
// distances (same travel mode for all) before taking final screenshots.
void buildGraph() {
    for (int i = 0; i < V; i++) adj[i] = nullptr;
    addRoad(0, 1, 4.5);  addRoad(0, 2, 5.2);  addRoad(0, 6, 3.1);
    addRoad(1, 2, 1.8);  addRoad(1, 3, 2.6);  addRoad(1, 4, 2.0);
    addRoad(2, 3, 1.4);  addRoad(2, 4, 1.1);  addRoad(3, 5, 2.3);
    addRoad(4, 5, 1.7);  addRoad(4, 6, 3.9);  addRoad(5, 6, 2.8);
}
void freeGraph() {
    for (int i = 0; i < V; i++) while (adj[i]) { Edge* t = adj[i]; adj[i] = t->next; delete t; }
}
void showGraph() {
    cout << "\nVertices:\n";
    for (int i = 0; i < V; i++) cout << "  " << i << " : " << locName[i] << "\n";
    cout << "\nAdjacency list (neighbours in alphabetical order):\n";
    for (int i = 0; i < V; i++) {
        cout << "  " << i << " (" << locName[i] << ") -> ";
        for (Edge* e = adj[i]; e; e = e->next) cout << "[" << e->to << ": " << locName[e->to] << ", " << e->w << " km] ";
        cout << "\n";
    }
}

void bfs(int s) {
    bool vis[V] = {false};
    int q[V], f = 0, r = 0;
    vis[s] = true; q[r++] = s;
    cout << "BFS order: ";
    while (f < r) {
        int u = q[f++];
        cout << u << " (" << locName[u] << ")";
        for (Edge* e = adj[u]; e; e = e->next)
            if (!vis[e->to]) { vis[e->to] = true; q[r++] = e->to; }
        if (f < r) cout << " -> ";
    }
    cout << "\n";
}
void dfsRec(int u, bool vis[], int& count) {
    vis[u] = true;
    if (count++) cout << " -> ";
    cout << u << " (" << locName[u] << ")";
    for (Edge* e = adj[u]; e; e = e->next)
        if (!vis[e->to]) dfsRec(e->to, vis, count);
}
void dfs(int s) {
    bool vis[V] = {false};
    int count = 0;
    cout << "DFS order: ";
    dfsRec(s, vis, count);
    cout << "\n";
}

void part3() {
    cout << "\n===== PART 3: GRAPH (ADJACENCY LIST), BFS, DFS =====\n";
    cout << "Travel mode used for distances: Driving (Google Maps)\n";
    buildGraph();
    showGraph();
    cout << "\nStart vertex = " << START << " (" << locName[START] << ")\n";
    bfs(START);
    dfs(START);
    freeGraph();
}

// ======================= PART 4: MIN-HEAP + DIJKSTRA =======================
struct HeapItem { double dist; int v; };

class MinHeap {
    HeapItem a[100];
    int n;
    static bool less(const HeapItem& x, const HeapItem& y) {
        return x.dist < y.dist || (x.dist == y.dist && x.v < y.v);
    }
public:
    MinHeap() : n(0) {}
    bool empty() const { return n == 0; }
    void insert(double d, int v) {
        int i = n++;
        a[i].dist = d; a[i].v = v;
        while (i > 0 && less(a[i], a[(i - 1) / 2])) {
            HeapItem t = a[i]; a[i] = a[(i - 1) / 2]; a[(i - 1) / 2] = t;
            i = (i - 1) / 2;
        }
    }
    HeapItem extractMin() {
        HeapItem top = a[0];
        a[0] = a[--n];
        int i = 0;
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, s = i;
            if (l < n && less(a[l], a[s])) s = l;
            if (r < n && less(a[r], a[s])) s = r;
            if (s == i) break;
            HeapItem t = a[i]; a[i] = a[s]; a[s] = t;
            i = s;
        }
        return top;
    }
    void display() const {
        cout << "    Heap array: [";
        for (int i = 0; i < n; i++) cout << "(" << a[i].dist << ", v" << a[i].v << ")" << (i + 1 < n ? ", " : "");
        cout << "]\n";
    }
};

void printPath(int pred[], int v) {
    if (pred[v] != -1) { printPath(pred, pred[v]); cout << " -> "; }
    cout << v << " (" << locName[v] << ")";
}

void part4() {
    cout << "\n===== PART 4: DIJKSTRA WITH OWN MIN-HEAP =====\n";
    buildGraph();
    double dist[V]; int pred[V];
    for (int i = 0; i < V; i++) { dist[i] = INF; pred[i] = -1; }
    MinHeap h;
    int ops = 0;
    dist[START] = 0;
    h.insert(0, START);
    cout << "Start = " << START << " (" << locName[START] << ")\n";
    cout << "\nHeap states after first five operations:\n";
    cout << "  Op 1: insert(0, v" << START << ")\n"; h.display();
    ops = 1;
    while (!h.empty()) {
        HeapItem t = h.extractMin();
        ops++;
        if (ops <= 5) { cout << "  Op " << ops << ": extractMin -> (" << t.dist << ", v" << t.v << ")\n"; h.display(); }
        if (t.dist > dist[t.v]) continue;               // lazy deletion: stale entry
        for (Edge* e = adj[t.v]; e; e = e->next) {
            double nd = dist[t.v] + e->w;
            if (nd < dist[e->to]) {
                dist[e->to] = nd; pred[e->to] = t.v;
                h.insert(nd, e->to);
                ops++;
                if (ops <= 5) { cout << "  Op " << ops << ": insert(" << nd << ", v" << e->to << ")\n"; h.display(); }
            }
        }
    }
    cout << "\nShortest distances from vertex " << START << ":\n";
    for (int i = 0; i < V; i++) {
        cout << "  To " << i << " (" << locName[i] << "): " << dist[i] << " km | Path: ";
        printPath(pred, i); cout << "\n";
    }
    cout << "\nShortest path to destination " << DEST << " (" << locName[DEST] << "):\n  ";
    printPath(pred, DEST);
    cout << "\n  Total distance = " << dist[DEST] << " km\n";
    freeGraph();
}

// ======================= PART 5: TOPOLOGICAL SORT =======================
const int C = 6;
string course[C] = {"Programming Fundamentals", "Object-Oriented Programming", "Data Structures",
                    "Algorithms", "Database Systems", "Software Engineering"};
int dep[C][C];

// Kahn's algorithm with array-based queue. Returns number of processed vertices.
int kahn(int order[]) {
    int indeg[C] = {0}, q[C], f = 0, r = 0, processed = 0;
    for (int i = 0; i < C; i++) for (int j = 0; j < C; j++) if (dep[i][j]) indeg[j]++;
    cout << "  Indegrees: ";
    for (int i = 0; i < C; i++) cout << i << ":" << indeg[i] << " ";
    cout << "\n  Zero-indegree vertices: ";
    for (int i = 0; i < C; i++) if (indeg[i] == 0) { q[r++] = i; cout << i << " "; }
    cout << "\n";
    while (f < r) {
        int u = q[f++];
        order[processed++] = u;
        cout << "  Process " << u << " (" << course[u] << ")\n";
        for (int j = 0; j < C; j++)
            if (dep[u][j] && --indeg[j] == 0) { q[r++] = j; cout << "    indegree of " << j << " became 0 -> enqueue\n"; }
    }
    return processed;
}

void part5() {
    cout << "\n===== PART 5: TOPOLOGICAL SORT & CYCLE DETECTION =====\n";
    for (int i = 0; i < C; i++) for (int j = 0; j < C; j++) dep[i][j] = 0;
    int edges[8][2] = {{0,1},{0,2},{1,2},{1,5},{2,3},{2,4},{3,5},{4,5}};
    cout << "Courses:\n";
    for (int i = 0; i < C; i++) cout << "  " << i << " : " << course[i] << "\n";
    cout << "Dependencies (A -> B means A before B):\n";
    for (int i = 0; i < 8; i++) {
        dep[edges[i][0]][edges[i][1]] = 1;
        cout << "  " << course[edges[i][0]] << " -> " << course[edges[i][1]] << "\n";
    }
    int order[C];
    cout << "\nRun 1: Kahn's algorithm\n";
    int p = kahn(order);
    if (p == C) {
        cout << "  Valid topological order: ";
        for (int i = 0; i < p; i++) cout << course[order[i]] << (i + 1 < p ? " -> " : "\n");
    } else cout << "  Cycle detected!\n";

    int a = 2, b = 3;
    cout << "\nAdding reverse edge of existing dependency " << course[a] << " -> " << course[b]
         << ": " << course[b] << " -> " << course[a] << " (creates a cycle)\n";
    dep[b][a] = 1;
    cout << "Run 2: Kahn's algorithm\n";
    p = kahn(order);
    cout << "  Processed " << p << " of " << C << " vertices.\n";
    if (p < C) cout << "  CYCLE DETECTED: processed < total, so no valid topological ordering exists.\n";
    else cout << "  Valid ordering exists.\n";
}

// ======================= MAIN =======================
int main() {
    printBanner();
    showParams();
    int ch;
    do {
        cout << "\n----------- MAIN MENU -----------\n"
             << "1. Part 1 - Hashing (Chaining & Linear Probing)\n"
             << "2. Part 2 - Binary Search Tree\n"
             << "3. Part 3 - Graph, BFS, DFS\n"
             << "4. Part 4 - Min-Heap & Dijkstra\n"
             << "5. Part 5 - Topological Sort & Cycle Detection\n"
             << "6. Run all parts\n"
             << "0. Exit\n"
             << "Enter choice: ";
        if (!(cin >> ch)) break;
        switch (ch) {
            case 1: part1(); break;
            case 2: part2(); break;
            case 3: part3(); break;
            case 4: part4(); break;
            case 5: part5(); break;
            case 6: part1(); part2(); part3(); part4(); part5(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    return 0;
}
