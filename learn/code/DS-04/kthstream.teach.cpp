// kthstream: n numbers arrive one by one, k is fixed. After each number print the k-th largest so far, or -1 if fewer than k numbers have arrived.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// A min-heap of at most k numbers, stored in h[1..size]. The root h[1] is the smallest of the k largest seen so far.
struct MinHeap {
    vector<int> h{0};                                  // h[0] is unused so that the children of i are 2i and 2i + 1

    int size() const { return (int)h.size() - 1; }
    int top() const { return h[1]; }

    void push(int x) {
        h.push_back(x);
        int i = size();
        while (i > 1 && h[i] < h[i / 2]) {             // sift up: while smaller than the parent
            swap(h[i], h[i / 2]);
            i /= 2;
        }
    }

    void replaceTop(int x) {                           // remove the root and add x, in one sift down
        h[1] = x;
        int i = 1, n = size();
        while (true) {
            int c = 2 * i;                             // the smaller child
            if (c > n) break;
            if (c + 1 <= n && h[c + 1] < h[c]) ++c;
            if (h[i] <= h[c]) break;
            swap(h[i], h[c]);
            i = c;
        }
    }
};

vector<int> kthLargestStream(const vector<int>& a, int k) {
    MinHeap heap;
    vector<int> out;
    for (int x : a) {
        if (heap.size() < k) heap.push(x);
        else if (x > heap.top()) heap.replaceTop(x);   // x beats the smallest of the k largest
        out.push_back(heap.size() < k ? -1 : heap.top());
    }
    return out;
}
// [endregion]

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    for (int v : kthLargestStream(a, k)) printf("%d\n", v);
}
