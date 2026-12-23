// Each ingredient has a sweetness (may be negative) and a taste score (may be negative).
// Choose any set, possibly empty, with total sweetness exactly 0 and the largest total taste.
#include <algorithm>
#include <iostream>
#include <vector>

// [region main]
int main() {
    int n;
    std::cin >> n;
    std::vector<int> sweet(n);
    std::vector<long long> taste(n);
    int lowest = 0, highest = 0;                       // the smallest and largest totals possible
    for (int i = 0; i < n; ++i) {
        std::cin >> sweet[i] >> taste[i];
        if (sweet[i] < 0) lowest += sweet[i];
        else highest += sweet[i];
    }
    const long long none = -(1LL << 60);               // "this total cannot be made"
    const int offset = -lowest;                        // total s lives at index s + offset
    std::vector<long long> best(highest - lowest + 1, none);
    best[offset] = 0;                                  // the empty set
    const int size = static_cast<int>(best.size());

    for (int i = 0; i < n; ++i) {
        int s = sweet[i];
        if (s >= 0)                                    // moving right: scan from the right
            for (int x = size - 1; x >= s; --x) best[x] = std::max(best[x], best[x - s] + taste[i]);
        else                                           // moving left: scan from the left
            for (int x = 0; x < size + s; ++x) best[x] = std::max(best[x], best[x - s] + taste[i]);
    }
    std::cout << best[offset] << '\n';
}
// [endregion]
