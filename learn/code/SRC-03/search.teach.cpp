// Binary search in a sorted array, teaching version.
// Input: n, then n strictly increasing integers, then q, then q targets.
// Output: for each target, its index, or -1 if it is not in the array.
#include <cassert>
#include <iostream>
#include <vector>

// [region search]
// Returns the index of target in a, or -1 if target is not there.
// Needs: a is sorted in increasing order.
int binarySearch(const std::vector<long long>& a, long long target) {
    int lo = 0;
    int hi = (int)a.size() - 1;           // the range still in play is a[lo..hi], both ends included
    while (lo <= hi) {                    // the range is not empty
        // Promise kept by every round: if target is anywhere in a, it is in a[lo..hi].
        int mid = lo + (hi - lo) / 2;     // the middle; this form never overflows
        assert(lo <= mid && mid <= hi);
        if (a[mid] == target) {
            return mid;                   // found it
        } else if (a[mid] < target) {
            lo = mid + 1;                 // a[mid] and everything left of it are too small
        } else {
            hi = mid - 1;                 // a[mid] and everything right of it are too big
        }
    }
    return -1;                            // the range is empty, so target is nowhere
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];
    int q;
    std::cin >> q;
    for (int k = 0; k < q; k++) {
        long long target;
        std::cin >> target;
        std::cout << binarySearch(a, target) << '\n';
    }
    return 0;
}
