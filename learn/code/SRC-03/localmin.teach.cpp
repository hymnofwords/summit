// Local minimum in an unsorted array, by the two-marker template.
// The program finds a local minimum in a small example, then checks the method on 10,000 random arrays.
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

// [region localmin]
// Needs n >= 2 and a[0] >= a[1]. Returns an index i whose value is <= each neighbour it has.
// Promise: a[lo] >= a[lo + 1] (the values fall into lo + 1), and
//          hi = n - 1, or a[hi] <= a[hi + 1] (the values do not fall after hi).
int localMinimum(const std::vector<int>& a) {
    int lo = 0, hi = (int)a.size() - 1;
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;          // mid < hi <= n - 1, so a[mid + 1] exists
        if (a[mid] <= a[mid + 1]) hi = mid;    // not falling after mid: a local minimum is at mid or to its left
        else lo = mid;                         // falling after mid: one is to the right of mid
    }
    return hi;                                 // a[hi - 1] >= a[hi] <= a[hi + 1] (if it exists)
}
// [endregion]

bool isLocalMinimum(const std::vector<int>& a, int i) {
    int n = (int)a.size();
    return (i == 0 || a[i] <= a[i - 1]) && (i == n - 1 || a[i] <= a[i + 1]);
}

int main() {
    std::vector<int> example = {9, 7, 8, 6, 2, 5, 4, 1, 3, 10};
    int i = localMinimum(example);
    std::cout << "example: index " << i << ", value " << example[i] << '\n';
    std::mt19937 rng(20261218);
    int checked = 0;
    for (int test = 0; test < 10000; test++) {
        int n = 2 + (int)(rng() % 30);
        std::vector<int> a(n);
        for (int& v : a) v = (int)(rng() % 10);
        if (a[0] < a[1]) std::swap(a[0], a[1]);   // make sure a[0] >= a[1]
        assert(isLocalMinimum(a, localMinimum(a)));
        checked++;
    }
    std::cout << "checked " << checked << " random arrays: every answer was a local minimum\n";
    return 0;
}
