// The jumping search: index of the last element <= x in a sorted array, or -1 if there is none.
// Input: n, n integers in non-decreasing order, q, then q values x.
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    int q;
    std::cin >> q;
    for (int t = 0; t < q; t++) {
        long long x;
        std::cin >> x;
        // [region jump]
        int k = -1;                                   // the last index known to hold a value <= x (-1: none yet)
        for (int b = n; b >= 1; b /= 2) {             // jump lengths n, n/2, n/4, ..., 1
            int jumps = 0;
            while (k + b < n && a[k + b] <= x) {      // jump while the landing spot is still <= x
                k += b;
                jumps++;
            }
            assert(jumps <= 2);                       // proved in the text, checked on every test
        }
        // [endregion]
        std::cout << k << '\n';
    }
    return 0;
}
