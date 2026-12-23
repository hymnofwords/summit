// Prints the trace for SRC-03.05: the peak of a mountain array.
#include <iostream>
#include <vector>
int main() {
    std::vector<int> a = {2, 5, 9, 14, 11, 7, 3, 1};
    int lo = -1, hi = (int)a.size() - 1, round = 0;
    std::cout << "| Round | lo | hi | mid | a[mid] | a[mid + 1] | Falling after mid? | Move |\n|---:|---:|---:|---:|---:|---:|---|---|\n";
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        bool falling = a[mid] > a[mid + 1];
        std::cout << "| " << ++round << " | " << lo << " | " << hi << " | " << mid << " | " << a[mid] << " | " << a[mid + 1] << " | " << (falling ? "yes" : "no")
                  << " | " << (falling ? "hi = " : "lo = ") << mid << " |\n";
        if (falling) hi = mid; else lo = mid;
    }
    std::cout << "\nThe peak is at index " << hi << ", value " << a[hi] << ".\n";
}
