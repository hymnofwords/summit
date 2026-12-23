// Courier piles, teaching version.
// Input: n H, then n pile sizes. A courier at speed s delivers s parcels an hour, one pile at a time,
// so a pile of p parcels takes ceil(p / s) whole hours. Output: the smallest integer s that finishes within H hours.
// Guaranteed: H >= n.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
// Hours needed at speed s: each pile takes ceil(p / s) whole hours.
long long hoursAt(const std::vector<long long>& pile, long long s) {
    long long hours = 0;
    for (long long p : pile) hours += (p + s - 1) / s;
    return hours;
}

// Smallest speed s with hoursAt(s) <= H.
long long slowestSpeed(const std::vector<long long>& pile, long long H) {
    long long lo = 0;                                                 // a speed that is too slow (imaginary: speed 0 never finishes)
    long long hi = *std::max_element(pile.begin(), pile.end());       // fast enough: every pile takes one hour and H >= n
    while (hi - lo > 1) {                                             // the answer is still somewhere in (lo, hi]
        long long mid = lo + (hi - lo) / 2;
        if (hoursAt(pile, mid) <= H) hi = mid;                        // mid is fast enough: the answer is mid or lower
        else lo = mid;                                                // mid is too slow: the answer is higher
    }
    return hi;
}
// [endregion]

int main() {
    int n;
    long long H;
    std::cin >> n >> H;
    std::vector<long long> pile(n);
    for (auto& p : pile) std::cin >> p;
    std::cout << slowestSpeed(pile, H) << "\n";
}
