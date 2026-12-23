// LNG-13 snippets: every region shown in the article, checked by assertions in main.
#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// [region address-of]
bool sameObject(const int& a, const int& b) {
    return &a == &b;                 // compare where they live, not what they hold
}
// [endregion]

// [region byte-offset]
long long byteOffset(const int* first, const int* elem) {
    return (elem - first) * (long long)sizeof(int);
}
// [endregion]

// [region grid-offset]
long long cellIndex(long long r, long long c, long long cols) {
    return r * cols + c;             // rows are stored one after another
}
// [endregion]

// [region swap-pointers]
void swapByPointer(int* p, int* q) {
    int tmp = *p;
    *p = *q;
    *q = tmp;
}
// [endregion]

// [region swap-references]
void swapByReference(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}
// [endregion]

// [region rotate-three]
void rotateThree(int& a, int& b, int& c) {   // a's value goes to b, b's to c, c's to a
    int last = c;
    c = b;
    b = a;
    a = last;
}
// [endregion]

// [region find-pointer]
int* findFirst(vector<int>& a, int x) {
    for (int& v : a)
        if (v == x) return &v;       // address of the real element
    return nullptr;                  // "there is none"
}
// [endregion]

// [region pointer-walk]
long long sumRange(const int* first, const int* last) {
    long long total = 0;
    for (const int* p = first; p != last; ++p) total += *p;
    return total;                    // last itself is never read
}
// [endregion]

// [region arrow]
struct Point { int x, y; };
void moveRight(Point* p, int dx) {
    if (p == nullptr) return;
    p->x += dx;                      // the same as (*p).x += dx
}
// [endregion]

// [region heap-array]
vector<int> squares(int n) {
    vector<int> sq(n);               // handle on the stack, n ints on the heap
    for (int i = 0; i < n; ++i) sq[i] = (i % 1000) * (i % 1000);
    return sq;                       // no element is copied on the way out
}
// [endregion]

// [region new-delete]
int sumWithNew(int n) {
    int* a = new int[n];             // n ints on the heap, not zeroed
    for (int i = 0; i < n; ++i) a[i] = i;
    int total = 0;
    for (int i = 0; i < n; ++i) total += a[i];
    delete[] a;                      // every new[] needs exactly one delete[]
    return total;
}
// [endregion]

// [region global-seen]
const int MAXV = 1'000'000;
bool seen[MAXV + 1];                 // static storage: starts all false

int countDistinct(const vector<int>& a) {
    int distinct = 0;
    for (int v : a)
        if (!seen[v]) { seen[v] = true; ++distinct; }
    for (int v : a) seen[v] = false; // undo only what this test touched
    return distinct;
}
// [endregion]

// [region static-local]
int smallestPrimeFactor(int x) {
    static int spf[100'001];         // static storage, name visible only here
    if (spf[2] == 0)                 // first call: build the table once
        for (int i = 2; i <= 100'000; ++i)
            if (spf[i] == 0)
                for (int j = i; j <= 100'000; j += i)
                    if (spf[j] == 0) spf[j] = i;
    return spf[x];
}
// [endregion]

// [region flat-grid]
struct Grid {
    int rows, cols;
    vector<int> cell;
    Grid(int r, int c) : rows(r), cols(c), cell((size_t)r * c) {}
    int& at(int r, int c) { return cell[(size_t)r * cols + c]; }
};
// [endregion]

// [region memory-cost]
const long long MB = 1024 * 1024;

long long megabytesNeeded(long long count, long long bytesEach) {
    long long bytes = count * bytesEach;
    return (bytes + MB - 1) / MB;    // rounded up
}

long long elementsThatFit(long long limitMb, long long bytesEach) {
    return limitMb * MB / bytesEach;
}
// [endregion]

// [region rolling-row]
long long countPaths(int rows, int cols) {
    vector<long long> row(cols, 1);              // one row in place of rows * cols
    for (int r = 1; r < rows; ++r)
        for (int c = 1; c < cols; ++c)
            row[c] = (row[c] + row[c - 1]) % 1'000'000'007;
    return row[cols - 1];
}
// [endregion]

// [region padding]
struct Loose { char tag; long long value; char flag; };   // 24 bytes
struct Tight { long long value; char tag; char flag; };   // 16 bytes
// [endregion]

// [region bit-flags]
bitset<1'000'000> flagBits;                       // 1 bit per flag: 125,000 bytes
// [endregion]

// [region sparse-points]
struct SparseGrid {                               // rows with few filled cells
    vector<int> start, col, value;                // row r owns positions start[r] .. start[r+1]-1
    int get(int r, int c) const {
        for (int k = start[r]; k < start[r + 1]; ++k)
            if (col[k] == c) return value[k];
        return -1;                                // an empty cell
    }
};
// [endregion]

// [region return-value]
vector<int> evens(const vector<int>& a) {
    vector<int> out;
    for (int x : a) if (x % 2 == 0) out.push_back(x);
    return out;                                   // safe: the caller receives the object itself
}
// [endregion]

// [region index-not-reference]
void appendDoubled(vector<int>& a, size_t i) {
    int x = a[i];                                 // copy the value before the vector may move
    a.push_back(2 * x);
    a[i] += 1;                                    // index again: always finds the current element
}
// [endregion]

// [region longer-const]
const string& longer(const string& a, const string& b) {
    return a.size() >= b.size() ? a : b;          // safe only while both arguments live
}
// [endregion]

// [region unique-node]
struct Node {
    int value;
    unique_ptr<Node> next;
};

unique_ptr<Node> pushFront(unique_ptr<Node> head, int value) {
    return make_unique<Node>(Node{value, std::move(head)});
}

long long sumList(const Node* head) {             // a plain pointer looks, it does not own
    long long total = 0;
    for (const Node* p = head; p != nullptr; p = p->next.get()) total += p->value;
    return total;
}
// [endregion]

// [region shared-count]
long sharedOwners() {
    auto a = make_shared<int>(42);                // one owner
    auto b = a;                                   // two owners, one int
    return a.use_count();
}
// [endregion]

// [region weak-look]
bool expiredAfterScope() {
    weak_ptr<int> look;
    {
        auto owner = make_shared<int>(7);
        look = owner;                             // look does not keep the int alive
    }
    return look.expired();
}
// [endregion]

// [region index-list]
struct IndexList {                                // "pointers" are positions in two vectors
    vector<int> value, next;                      // next = -1 means "no next node"
    int head = -1;
    void pushFront(int v) {
        value.push_back(v);
        next.push_back(head);
        head = (int)value.size() - 1;
    }
};
// [endregion]

int main() {
    int x = 5, y = 5;
    int& alias = x;
    assert(sameObject(x, alias) && !sameObject(x, y));
    int arr[4] = {10, 20, 30, 40};
    assert(byteOffset(arr, &arr[3]) == 12);
    assert(reinterpret_cast<uintptr_t>(&arr[1]) - reinterpret_cast<uintptr_t>(&arr[0]) == 4);
    assert(cellIndex(2, 3, 5) == 13);
    int grid[3][5] = {};
    assert(&grid[2][3] - &grid[2][0] == 3);

    int a = 1, b = 2, c = 3;
    swapByPointer(&a, &b);  assert(a == 2 && b == 1);
    swapByReference(a, b);  assert(a == 1 && b == 2);
    rotateThree(a, b, c);   assert(a == 3 && b == 1 && c == 2);

    vector<int> v{4, 7, 9};
    if (int* p = findFirst(v, 7)) *p = 70;
    assert(v[1] == 70 && findFirst(v, 8) == nullptr);
    assert(sumRange(v.data(), v.data() + v.size()) == 83);
    assert(sumRange(arr + 1, arr + 3) == 50 && sumRange(arr, arr) == 0);
    Point pt{1, 2};
    moveRight(&pt, 4); moveRight(nullptr, 4);
    assert(pt.x == 5 && pt.y == 2);

    assert(squares(5)[3] == 9 && squares(0).empty());
    assert(sumWithNew(5) == 10);

    assert(countDistinct({3, 3, 1'000'000}) == 2);
    assert(countDistinct({3}) == 1);
    assert(none_of(begin(seen), end(seen), [](bool s) { return s; }));
    assert(smallestPrimeFactor(91) == 7 && smallestPrimeFactor(97) == 97);
    Grid g(3, 4);
    g.at(2, 1) = 8;
    assert(g.cell[9] == 8 && g.at(0, 0) == 0);

    assert(elementsThatFit(256, 4) == 67'108'864);
    assert(elementsThatFit(256, 8) == 33'554'432);
    assert(megabytesNeeded(1'000'000, 4) == 4);
    assert(megabytesNeeded(10'000'000'000LL, 4) == 38'147);
    assert(countPaths(3, 3) == 6 && countPaths(1, 5) == 1 && countPaths(2, 2) == 2);
    assert(sizeof(Loose) == 24 && sizeof(Tight) == 16);
    assert(sizeof(flagBits) == 125'000);

    SparseGrid sg{{0, 2, 2, 3}, {1, 4, 0}, {11, 14, 30}};
    assert(sg.get(0, 4) == 14 && sg.get(1, 0) == -1 && sg.get(2, 0) == 30);

    assert((evens({1, 2, 4}) == vector<int>{2, 4}));
    vector<int> w{5};
    appendDoubled(w, 0);
    assert((w == vector<int>{6, 10}));
    string s1 = "stack", s2 = "heap";
    assert(&longer(s1, s2) == &s1);

    unique_ptr<Node> head;
    for (int i = 1; i <= 4; ++i) head = pushFront(std::move(head), i);
    assert(head->value == 4 && sumList(head.get()) == 10);
    assert(sharedOwners() == 2 && expiredAfterScope());
    IndexList il;
    for (int i = 1; i <= 3; ++i) il.pushFront(i * 10);
    long long t = 0;
    for (int i = il.head; i != -1; i = il.next[i]) t += il.value[i];
    assert(t == 60 && il.value[il.head] == 30);
    assert(sizeof(int*) == 8 && sizeof(unique_ptr<int>) == 8 && sizeof(shared_ptr<int>) == 16);
    cout << "snippets ok\n";
}
