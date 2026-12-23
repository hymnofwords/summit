#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- 01 binary heap
// [region heap-layout]
// A heap lives in an array. With places counted from 1, the parent of i is i / 2 and the children are 2i and 2i + 1.
constexpr int parentOf(int i) { return i / 2; }
constexpr int leftOf(int i) { return 2 * i; }
constexpr int rightOf(int i) { return 2 * i + 1; }
static_assert(parentOf(6) == 3 && leftOf(3) == 6 && rightOf(3) == 7);
// [endregion]

// [region heap-siftup]
// Min-heap, h[0] unused. Let the element at place i float up while it is smaller than its parent.
void siftUp(vector<int>& h, int i) {
    while (i > 1 && h[i] < h[parentOf(i)]) {
        swap(h[i], h[parentOf(i)]);
        i = parentOf(i);
    }
}
// [endregion]

// [region heap-siftdown]
// Let the element at place i sink while a child is smaller. n is the number of elements in the heap.
void siftDown(vector<int>& h, int i, int n) {
    while (leftOf(i) <= n) {
        int c = leftOf(i);
        if (c + 1 <= n && h[c + 1] < h[c]) ++c;      // the smaller child
        if (h[i] <= h[c]) break;
        swap(h[i], h[c]);
        i = c;
    }
}
// [endregion]

// [region heap-push-pop]
void heapPush(vector<int>& h, int x) {
    h.push_back(x);
    siftUp(h, (int)h.size() - 1);
}
int heapPop(vector<int>& h) {
    int top = h[1];
    h[1] = h.back();                                 // the last element takes the root's place
    h.pop_back();
    if (h.size() > 1) siftDown(h, 1, (int)h.size() - 1);
    return top;
}
// [endregion]

// [region heap-build]
// Turn h[1..n] into a heap by sinking every non-leaf, from the last one back to the root: O(n) in all.
void buildHeap(vector<int>& h, int n) {
    for (int i = n / 2; i >= 1; --i) siftDown(h, i, n);
}
// [endregion]

// [region heap-stl]
// The library does the same: make_heap, push_heap, pop_heap work on a vector. They build a MAX-heap unless you pass greater<>.
vector<int> stlHeapOrder() {
    vector<int> v = {5, 1, 4, 2, 3};
    make_heap(v.begin(), v.end());                   // O(n)
    vector<int> out;
    while (!v.empty()) {
        pop_heap(v.begin(), v.end());                // moves the largest to the back
        out.push_back(v.back());
        v.pop_back();
    }
    return out;
}
// [endregion]

bool isMinHeap(const vector<int>& h) {
    for (int i = 2; i < (int)h.size(); ++i)
        if (h[i] < h[i / 2]) return false;
    return true;
}

// ---------------------------------------------------------------- 02 heapsort
// [region hs-sort]
// Heapsort, 0-based places: the children of i are 2i + 1 and 2i + 2. A MAX-heap puts the largest at the front,
// and each pass swaps it to the end of the array, so the sorted part grows from the back.
void siftDownMax(vector<int>& a, int i, int n) {
    while (2 * i + 1 < n) {
        int c = 2 * i + 1;
        if (c + 1 < n && a[c + 1] > a[c]) ++c;       // the larger child
        if (a[i] >= a[c]) break;
        swap(a[i], a[c]);
        i = c;
    }
}
void heapSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = n / 2 - 1; i >= 0; --i) siftDownMax(a, i, n);   // build the heap
    for (int end = n - 1; end > 0; --end) {
        swap(a[0], a[end]);                          // the largest goes to its final place
        siftDownMax(a, 0, end);                      // repair the smaller heap a[0..end)
    }
}
// [endregion]

// [region hs-stl]
vector<int> stlHeapSort(vector<int> v) {
    make_heap(v.begin(), v.end());
    sort_heap(v.begin(), v.end());                   // repeated pop_heap, leaves the vector in increasing order
    return v;
}
// [endregion]

// [region hs-count]
// Count the comparisons of keys that heapsort makes, to see the n log n growth.
ll heapSortComparisons(vector<int> a) {
    ll cmp = 0;
    auto sink = [&](int i, int n) {
        while (2 * i + 1 < n) {
            int c = 2 * i + 1;
            if (c + 1 < n) { ++cmp; if (a[c + 1] > a[c]) ++c; }
            ++cmp;
            if (a[i] >= a[c]) break;
            swap(a[i], a[c]);
            i = c;
        }
    };
    int n = (int)a.size();
    for (int i = n / 2 - 1; i >= 0; --i) sink(i, n);
    for (int end = n - 1; end > 0; --end) { swap(a[0], a[end]); sink(0, end); }
    return cmp;
}
// [endregion]

// ---------------------------------------------------------------- 03 balanced trees
struct TNode { int key, l = -1, r = -1; };

// [region bst-insert]
// A plain binary search tree in an array: smaller keys go left, larger keys go right. No balancing at all.
int bstInsert(vector<TNode>& t, int root, int key) {
    t.push_back({key});
    int id = (int)t.size() - 1;
    if (root == -1) return id;
    int cur = root;
    while (true) {
        int& next = key < t[cur].key ? t[cur].l : t[cur].r;
        if (next == -1) { next = id; return root; }
        cur = next;
    }
}
// [endregion]

// [region bst-height]
// Height counted in nodes: an empty tree has height 0, a single node has height 1.
int bstHeight(const vector<TNode>& t, int v) {
    if (v == -1) return 0;
    return 1 + max(bstHeight(t, t[v].l), bstHeight(t, t[v].r));
}
void inorder(const vector<TNode>& t, int v, vector<int>& out) {
    if (v == -1) return;
    inorder(t, t[v].l, out);
    out.push_back(t[v].key);                         // left subtree, then the node, then the right subtree: sorted order
    inorder(t, t[v].r, out);
}
// [endregion]

// [region bst-rotate]
// A rotation changes the shape of a tree and keeps the in-order sequence. It moves O(1) links.
int rotateLeft(vector<TNode>& t, int x) {            // x's right child y becomes the root of the subtree
    int y = t[x].r;
    t[x].r = t[y].l;
    t[y].l = x;
    return y;
}
int rotateRight(vector<TNode>& t, int y) {           // the mirror image
    int x = t[y].l;
    t[y].l = t[x].r;
    t[x].r = y;
    return x;
}
// [endregion]

// [region avl-insert]
// A height-balanced (AVL) tree: after every insert, the heights of the two children of a node differ by at most 1.
// A red-black tree keeps a looser balance with colours, and std::set is usually one.
struct Avl {
    vector<int> key, l, r, h;                         // h = height in nodes
    int height(int v) const { return v == -1 ? 0 : h[v]; }
    void fix(int v) { h[v] = 1 + max(height(l[v]), height(r[v])); }
    int rotL(int x) { int y = r[x]; r[x] = l[y]; l[y] = x; fix(x); fix(y); return y; }
    int rotR(int y) { int x = l[y]; l[y] = r[x]; r[x] = y; fix(y); fix(x); return x; }
    int insert(int v, int k) {                        // returns the new root of this subtree
        if (v == -1) {
            key.push_back(k); l.push_back(-1); r.push_back(-1); h.push_back(1);
            return (int)key.size() - 1;
        }
        if (k < key[v]) l[v] = insert(l[v], k); else r[v] = insert(r[v], k);
        fix(v);
        int bal = height(l[v]) - height(r[v]);
        if (bal > 1) {                                // left side too tall
            if (height(l[l[v]]) < height(r[l[v]])) l[v] = rotL(l[v]);   // left-right case: first straighten the left child
            return rotR(v);
        }
        if (bal < -1) {                               // right side too tall
            if (height(r[r[v]]) < height(l[r[v]])) r[v] = rotR(r[v]);
            return rotL(v);
        }
        return v;
    }
};
// [endregion]

// [region avl-bound]
// The fewest nodes an AVL tree of height h can have: minNodes(h) = minNodes(h-1) + minNodes(h-2) + 1.
// It grows like the Fibonacci numbers, so the height is at most about 1.44 * log2(n).
ll avlMinNodes(int h) {
    ll a = 0, b = 1;                                  // heights 0 and 1
    for (int i = 2; i <= h; ++i) { ll c = a + b + 1; a = b; b = c; }
    return h == 0 ? 0 : b;
}
int avlMaxHeight(ll n) {
    int h = 0;
    while (avlMinNodes(h + 1) <= n) ++h;
    return h;
}
// [endregion]

// ---------------------------------------------------------------- 04 why set is O(log n)
// [region set-descent]
// Searching a balanced tree is a descent: each comparison throws away one side. The loop below counts the comparisons.
int stepsToFind(const vector<int>& sorted, int key) {
    int lo = 0, hi = (int)sorted.size() - 1, steps = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;                      // the root of the subtree sorted[lo..hi]
        ++steps;
        if (sorted[mid] == key) return steps;
        if (sorted[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return steps;
}
// [endregion]

// [region set-sizes]
// If every node also stores the number of keys below it, the k-th smallest is found by one descent. Here the tree is implicit:
// the node for sorted[lo..hi] is sorted[mid], and its left subtree has mid - lo keys.
int kthByDescent(const vector<int>& sorted, int k) {  // k from 1
    int lo = 0, hi = (int)sorted.size() - 1;
    while (true) {
        int mid = (lo + hi) / 2, leftSize = mid - lo;
        if (k <= leftSize) hi = mid - 1;
        else if (k == leftSize + 1) return sorted[mid];
        else { k -= leftSize + 1; lo = mid + 1; }
    }
}
// [endregion]

// [region set-stl]
// What the library offers on top of the tree: ordered walk, lower_bound, and erase by iterator, all O(log n) or O(1) per step.
vector<int> setDemo() {
    set<int> s = {40, 10, 30, 20};
    vector<int> out;
    auto it = s.lower_bound(25);                      // first key >= 25
    out.push_back(*it);                               // 30
    out.push_back(*prev(it));                         // 20
    s.erase(it);                                      // O(1) amortised once you hold the iterator
    out.push_back((int)s.size());                     // 3
    for (int x : s) out.push_back(x);                 // 10 20 40, in order
    return out;
}
// [endregion]

// ---------------------------------------------------------------- 05 linked lists
// [region ll-array]
// A doubly linked list in two arrays. Place 0 is a sentinel that stands for both ends, so no case needs a special test.
struct ArrayList {
    vector<int> value{0}, next{0}, prev{0};           // place 0: sentinel pointing at itself
    int insertAfter(int p, int x) {                   // O(1): put x after place p, return its place
        int id = (int)value.size();
        value.push_back(x);
        next.push_back(next[p]);
        prev.push_back(p);
        prev[next[p]] = id;
        next[p] = id;
        return id;
    }
    void erase(int p) {                               // O(1): unlink place p
        next[prev[p]] = next[p];
        prev[next[p]] = prev[p];
    }
    vector<int> toVector() const {
        vector<int> out;
        for (int p = next[0]; p != 0; p = next[p]) out.push_back(value[p]);
        return out;
    }
};
// [endregion]

// [region ll-std-list]
// std::list: iterators and references stay valid when other elements are inserted or erased, and splice moves nodes without copying.
vector<int> listDemo() {
    list<int> a = {1, 2, 3}, b = {10, 20};
    auto two = next(a.begin());                       // points at 2
    a.insert(a.begin(), 0);                           // 0 1 2 3: `two` is still valid
    a.splice(a.end(), b);                             // 0 1 2 3 10 20, and b is empty: O(1), nothing is copied
    a.erase(prev(a.end()));                           // 0 1 2 3 10
    vector<int> out(a.begin(), a.end());
    out.push_back(*two);                              // 2
    out.push_back((int)b.size());                     // 0
    return out;
}
// [endregion]

// [region ll-reverse]
// Reverse a singly linked list by turning every pointer around. O(n) time, O(1) extra space. -1 means the end.
int reverseList(vector<int>& next, int head) {
    int prevNode = -1;
    while (head != -1) {
        int following = next[head];
        next[head] = prevNode;
        prevNode = head;
        head = following;
    }
    return prevNode;
}
// [endregion]

int main() {
    // 01
    vector<int> h = {0};
    for (int x : {5, 3, 8, 1, 9, 2}) heapPush(h, x);
    assert(isMinHeap(h) && h[1] == 1);
    vector<int> popped;
    while (h.size() > 1) popped.push_back(heapPop(h));
    assert((popped == vector<int>{1, 2, 3, 5, 8, 9}));
    vector<int> b = {0, 9, 6, 8, 2, 4, 1, 7, 3, 5};
    buildHeap(b, 9);
    assert(isMinHeap(b) && b[1] == 1);
    assert((stlHeapOrder() == vector<int>{5, 4, 3, 2, 1}));
    // 02
    vector<int> a = {4, 10, 3, 5, 1, 8, 7, 2, 2};
    heapSort(a);
    assert(is_sorted(a.begin(), a.end()) && a.front() == 1 && a.back() == 10);
    assert((stlHeapSort({3, 1, 2}) == vector<int>{1, 2, 3}));
    mt19937 rng(7);
    vector<int> big(1000);
    for (int& x : big) x = (int)(rng() % 100);
    vector<int> sorted = big;
    sort(sorted.begin(), sorted.end());
    heapSort(big);
    assert(big == sorted);
    assert(heapSortComparisons(sorted) > 0);
    // 03
    vector<TNode> t;
    int root = -1;
    for (int k = 1; k <= 100; ++k) root = bstInsert(t, root, k);
    assert(bstHeight(t, root) == 100);                // sorted input: a path
    vector<TNode> t2;
    int root2 = -1;
    for (int k : {4, 2, 6, 1, 3, 5, 7}) root2 = bstInsert(t2, root2, k);
    assert(bstHeight(t2, root2) == 3);
    vector<int> in;
    inorder(t2, root2, in);
    assert((in == vector<int>{1, 2, 3, 4, 5, 6, 7}));
    vector<TNode> t3;
    int r3 = -1;
    for (int k : {1, 2, 3}) r3 = bstInsert(t3, r3, k);
    int newRoot = rotateLeft(t3, r3);
    vector<int> in3;
    inorder(t3, newRoot, in3);
    assert((in3 == vector<int>{1, 2, 3}) && bstHeight(t3, newRoot) == 2);
    newRoot = rotateRight(t3, newRoot);
    assert(bstHeight(t3, newRoot) == 3);
    Avl avl;
    int ar = -1;
    for (int k = 1; k <= 1000; ++k) ar = avl.insert(ar, k);
    assert(avl.height(ar) <= avlMaxHeight(1000) && avl.height(ar) <= 14);
    assert(avlMinNodes(1) == 1 && avlMinNodes(2) == 2 && avlMinNodes(3) == 4 && avlMinNodes(4) == 7 && avlMinNodes(5) == 12);
    // 04
    vector<int> s(1000);
    iota(s.begin(), s.end(), 1);
    int worst = 0;
    for (int k : s) worst = max(worst, stepsToFind(s, k));
    assert(worst == 10);
    assert(kthByDescent(s, 1) == 1 && kthByDescent(s, 500) == 500 && kthByDescent(s, 1000) == 1000);
    assert((setDemo() == vector<int>{30, 20, 3, 10, 20, 40}));
    // 05
    ArrayList al;
    int p1 = al.insertAfter(0, 10);
    int p2 = al.insertAfter(p1, 30);
    al.insertAfter(p1, 20);
    assert((al.toVector() == vector<int>{10, 20, 30}));
    al.erase(p2);
    al.erase(p1);
    assert((al.toVector() == vector<int>{20}));
    assert((listDemo() == vector<int>{0, 1, 2, 3, 10, 2, 0}));
    vector<int> nx = {1, 2, 3, -1};                   // 0 -> 1 -> 2 -> 3
    int head = reverseList(nx, 0);
    assert(head == 3 && nx[3] == 2 && nx[2] == 1 && nx[1] == 0 && nx[0] == -1);
    puts("snippets ok");
}
