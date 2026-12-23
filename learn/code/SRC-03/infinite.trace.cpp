// Prints the trace for SRC-03.03: a "last element <= x" search that gets stuck.
// The buggy loop is run with a cap of 6 rounds so that the trace ends.
#include <iostream>
#include <vector>
int main() {
    std::vector<int> a = {1, 3, 5, 7};
    int x = 6, lo = 0, hi = 3;
    std::cout << "| Round | lo | hi | mid = (lo + hi) / 2 | a[mid] | a[mid] ≤ " << x << "? | Move |\n|---:|---:|---:|---:|---:|---|---|\n";
    for (int round = 1; round <= 6 && lo < hi; round++) {
        int mid = (lo + hi) / 2;                 // rounds down
        bool small = a[mid] <= x;
        std::cout << "| " << round << " | " << lo << " | " << hi << " | " << mid << " | " << a[mid] << " | " << (small ? "yes" : "no") << " | "
                  << (small ? "lo = mid = " : "hi = mid − 1 = ") << (small ? mid : mid - 1) << " |\n";
        if (small) lo = mid; else hi = mid - 1;
    }
    std::cout << "\nAfter 6 rounds lo = " << lo << " and hi = " << hi << ". Nothing has changed since round 3, and nothing ever will.\n";
}
