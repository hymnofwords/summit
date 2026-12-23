// DS-03.01: a stack gives back the newest item, a queue gives back the oldest. Both need only a plain array.
#include <bits/stdc++.h>
using namespace std;

// [region array-stack]
// A stack in an array. `size` is the number of items, so the top item sits at data[size - 1].
struct ArrayStack {
    vector<int> data;
    int size = 0;
    explicit ArrayStack(int capacity) : data(capacity) {}
    bool empty() const { return size == 0; }
    bool push(int x) {                        // false means "overflow": no room left
        if (size == (int)data.size()) return false;
        data[size++] = x;
        return true;
    }
    int top() const { assert(!empty()); return data[size - 1]; }
    int pop() { assert(!empty()); return data[--size]; }   // empty stack = "underflow", a bug in the caller
};
// [endregion]

// [region ring-queue]
// A queue in a ring of `capacity` cells. `head` is where the oldest item sits, and the next free cell is
// (head + size) % capacity. Cells are reused, so the queue can run for ever as long as it never holds more
// than `capacity` items at once.
struct RingQueue {
    vector<int> data;
    int head = 0, size = 0;
    explicit RingQueue(int capacity) : data(capacity) {}
    bool empty() const { return size == 0; }
    bool push(int x) {
        if (size == (int)data.size()) return false;
        data[(head + size) % data.size()] = x;
        ++size;
        return true;
    }
    int front() const { assert(!empty()); return data[head]; }
    int pop() {
        assert(!empty());
        int x = data[head];
        head = (head + 1) % data.size();
        --size;
        return x;
    }
};
// [endregion]

// [region library-versions]
// The same two structures from the standard library, and a deque that can work at both ends.
// Remember: pop() returns nothing in the library, so read top() or front() first.
int libraryStackSum(const vector<int>& xs) {
    stack<int> s;
    for (int x : xs) s.push(x);
    int weighted = 0, place = 1;
    while (!s.empty()) { weighted += place++ * s.top(); s.pop(); }   // newest item gets weight 1
    return weighted;
}
int libraryQueueSum(const vector<int>& xs) {
    queue<int> q;
    for (int x : xs) q.push(x);
    int weighted = 0, place = 1;
    while (!q.empty()) { weighted += place++ * q.front(); q.pop(); }  // oldest item gets weight 1
    return weighted;
}
// [endregion]

int main() {
    cout << "Push 1 2 3 4 5, then pop everything:\n\n| structure | order out |\n|---|---|\n";
    ArrayStack st(8);
    RingQueue rq(8);
    for (int v = 1; v <= 5; ++v) { st.push(v); rq.push(v); }
    string outS, outQ;
    while (!st.empty()) outS += to_string(st.pop()) + " ";
    while (!rq.empty()) outQ += to_string(rq.pop()) + " ";
    cout << "| stack (last in, first out) | " << outS << "|\n| queue (first in, first out) | " << outQ << "|\n";
    assert(outS == "5 4 3 2 1 " && outQ == "1 2 3 4 5 ");

    cout << "\nA ring of 4 cells while items come and go (head is the cell of the oldest item):\n\n| step | action | head | items in queue (oldest first) |\n|---:|---|---:|---|\n";
    RingQueue ring(4);
    deque<int> shadow;
    int step = 0;
    auto show = [&](const string& what) {
        string items;
        for (int i = 0; i < ring.size; ++i) items += to_string(ring.data[(ring.head + i) % 4]) + " ";
        cout << "| " << ++step << " | " << what << " | " << ring.head << " | " << (items.empty() ? string("(empty)") : items) << " |\n";
    };
    for (int v : {10, 20, 30}) { assert(ring.push(v)); shadow.push_back(v); show("push " + to_string(v)); }
    int got = ring.pop(); assert(got == shadow.front()); shadow.pop_front(); show("pop -> " + to_string(got));
    for (int v : {40, 50}) { assert(ring.push(v)); shadow.push_back(v); show("push " + to_string(v)); }
    assert(!ring.push(60)); show("push 60 refused: full");
    got = ring.pop(); assert(got == shadow.front()); shadow.pop_front(); show("pop -> " + to_string(got));
    assert(ring.push(70)); shadow.push_back(70); show("push 70 (lands in cell 1, the freed one)");

    // Both array versions must behave exactly like the library on long random runs.
    mt19937 rng(20270105);
    long long ops = 0;
    for (int round = 0; round < 200; ++round) {
        ArrayStack a(6); stack<int> b;
        RingQueue c(6); queue<int> d;
        for (int i = 0; i < 300; ++i, ops += 2) {
            int x = rng() % 1000, act = rng() % 3;
            if (act < 2) {
                bool okA = a.push(x), okC = c.push(x);
                assert(okA == ((int)b.size() < 6) && okC == ((int)d.size() < 6));
                if (okA) b.push(x);
                if (okC) d.push(x);
            } else {
                assert(a.empty() == b.empty() && c.empty() == d.empty());
                if (!b.empty()) { assert(a.top() == b.top()); assert(a.pop() == b.top()); b.pop(); }
                if (!d.empty()) { assert(c.front() == d.front()); assert(c.pop() == d.front()); d.pop(); }
            }
        }
    }
    vector<int> xs = {4, 8, 15, 16, 23};
    assert(libraryStackSum(xs) == 1 * 23 + 2 * 16 + 3 * 15 + 4 * 8 + 5 * 4);
    assert(libraryQueueSum(xs) == 1 * 4 + 2 * 8 + 3 * 15 + 4 * 16 + 5 * 23);
    cout << "\nBoth arrays matched the library on " << ops << " random operations, including every full and every empty moment.\n";
    cout << "Weighted sums for 4 8 15 16 23: stack order " << libraryStackSum(xs) << ", queue order " << libraryQueueSum(xs) << ".\n";
}
