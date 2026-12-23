// Buggy on purpose (DS-08.04, watch "An int counter"): the inversion count is kept in an int.
// Input: n, then n values (0 <= value < n, so no compression is needed). Prints the count.
// For n = 200000 values in decreasing order the true count, 19999900000, does not fit in int.
#include <iostream>
#include <vector>

std::vector<int> node;
int size;
void add(int k, int lo, int hi, int box) {
    if (lo == hi) { node[k]++; return; }
    int mid = lo + (hi - lo) / 2;
    if (box <= mid) add(2 * k, lo, mid, box); else add(2 * k + 1, mid + 1, hi, box);
    node[k] = node[2 * k] + node[2 * k + 1];
}
int count(int k, int lo, int hi, int l, int r) {
    if (r < lo || hi < l) return 0;
    if (l <= lo && hi <= r) return node[k];
    int mid = lo + (hi - lo) / 2;
    return count(2 * k, lo, mid, l, r) + count(2 * k + 1, mid + 1, hi, l, r);
}
int main() {
    int n;
    std::cin >> n;
    size = n;
    node.assign(4 * n, 0);
    int inversions = 0;                       // BUG: up to n(n-1)/2, far beyond int
    for (int j = 0; j < n; j++) {
        int v;
        std::cin >> v;
        if (v + 1 <= n - 1) inversions += count(1, 0, n - 1, v + 1, n - 1);
        add(1, 0, n - 1, v);
    }
    std::cout << inversions << '\n';
    return 0;
}
