// lower_bound and upper_bound written by hand with the two-marker template, teaching version.
// Input: n, n integers in non-decreasing order, q, then q values x.
// Output per x: the index of the first element >= x, and of the first element > x (n if none).
#include <cassert>
#include <iostream>
#include <vector>

// [region lower]
// First index i with a[i] >= x, or n if there is none.
int myLowerBound(const std::vector<long long>& a, long long x) {
    int n = (int)a.size();
    int lo = -1;          // marker on a "no": a[lo] < x  (index -1 is an imaginary "no" before the array)
    int hi = n;           // marker on a "yes": a[hi] >= x (index n is an imaginary "yes" after the array)
    while (hi - lo > 1) {                  // some index between the markers is still undecided
        int mid = lo + (hi - lo) / 2;      // strictly between lo and hi, so a real index
        assert(lo < mid && mid < hi);
        if (a[mid] >= x) hi = mid;         // mid is a "yes": move the yes-marker there
        else lo = mid;                     // mid is a "no": move the no-marker there
    }
    return hi;                             // the markers are neighbours: hi is the first "yes"
}
// [endregion]

// [region upper]
// First index i with a[i] > x, or n if there is none. Only the question changes.
int myUpperBound(const std::vector<long long>& a, long long x) {
    int lo = -1, hi = (int)a.size();
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > x) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    int q;
    std::cin >> q;
    for (int k = 0; k < q; k++) {
        long long x;
        std::cin >> x;
        std::cout << myLowerBound(a, x) << ' ' << myUpperBound(a, x) << '\n';
    }
    return 0;
}
