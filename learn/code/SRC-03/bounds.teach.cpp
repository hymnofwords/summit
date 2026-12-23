// Answering position questions on a sorted array with the library searches, teaching version.
// Input: n, then n integers in non-decreasing order (repeats allowed), then q, then q values x.
// For each x print six numbers:
//   lower  = index of the first element >= x      (n if there is none)
//   upper  = index of the first element >  x      (n if there is none)
//   count  = how many elements equal x
//   has    = 1 if x is in the array, else 0
//   last   = index of the last element <= x       (-1 if there is none)
//   near   = the element closest to x (the smaller one on a tie); n = 0 prints "none"
#include <algorithm>
#include <iostream>
#include <vector>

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
        // [region positions]
        auto lowIt = std::lower_bound(a.begin(), a.end(), x);   // first element >= x
        auto upIt = std::upper_bound(a.begin(), a.end(), x);    // first element >  x
        int lower = (int)(lowIt - a.begin());                    // iterator -> index
        int upper = (int)(upIt - a.begin());
        int count = upper - lower;                               // the copies of x sit in a[lower..upper-1]
        bool has = lower < n && a[lower] == x;                   // check before reading a[lower]
        int last = upper - 1;                                    // last element <= x, or -1
        // [endregion]
        // [region nearest]
        // The closest element is either the first one >= x or the one just before it.
        std::cout << lower << ' ' << upper << ' ' << count << ' ' << (has ? 1 : 0) << ' ' << last << ' ';
        if (n == 0) {
            std::cout << "none\n";
        } else if (lower == n) {
            std::cout << a[n - 1] << '\n';                       // every element is smaller than x
        } else if (lower == 0) {
            std::cout << a[0] << '\n';                           // every element is at least x
        } else {
            long long above = a[lower], below = a[lower - 1];
            std::cout << (x - below <= above - x ? below : above) << '\n';
        }
        // [endregion]
    }
    return 0;
}
