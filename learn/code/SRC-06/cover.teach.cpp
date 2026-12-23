// Every flavour, teaching version.
// Input: n c, then n integers in 1..c (the flavour of each sweet on a belt, in order).
// Output: the length of the shortest contiguous stretch that holds every flavour 1..c at least once, or -1 if none does.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
int shortestWithAllFlavours(const std::vector<int>& a, int c) {
    int n = (int)a.size();
    std::vector<int> count(c + 1, 0);            // the tally board: how many of each flavour are in the window
    int present = 0;                             // how many flavours have a tally of at least 1
    int best = n + 1;
    int l = 0;
    for (int r = 0; r < n; ++r) {
        if (count[a[r]]++ == 0) ++present;       // a new flavour joined the window
        while (present == c) {                   // the window has everything: record it, then try to shrink it
            best = std::min(best, r - l + 1);
            if (--count[a[l]] == 0) --present;   // a flavour just left the window for good
            ++l;
        }
    }
    return best == n + 1 ? -1 : best;
}
// [endregion]

int main() {
    int n, c;
    std::cin >> n >> c;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << shortestWithAllFlavours(a, c) << "\n";
}
