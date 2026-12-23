#include <bits/stdc++.h>
using namespace std;
// How often does a greedy rule that looks sensible give the best answer?
// (1) Whole-item bag, richest value per kilo first. (2) Coin sets with 1 and three more coins up to 15.
int main() {
    mt19937_64 rng(2027);
    int bagSets = 5000, bagOk = 0;
    for (int s = 0; s < bagSets; ++s) {
        int n = 3 + rng() % 4, cap = 8 + (int)(rng() % 8);
        vector<pair<int, int>> items;
        for (int i = 0; i < n; ++i) items.push_back({1 + (int)(rng() % 9), 1 + (int)(rng() % 20)});
        int best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int w = 0, v = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) { w += items[i].first; v += items[i].second; }
            if (w <= cap) best = max(best, v);
        }
        auto q = items;
        sort(q.begin(), q.end(), [](const auto& a, const auto& b) { return a.second * b.first > b.second * a.first; });
        int rest = cap, value = 0;
        for (auto [w, v] : q) if (w <= rest) { rest -= w; value += v; }
        bagOk += value == best;
    }
    int coinSets = 0, coinOk = 0;
    for (int s = 0; s < 3000; ++s) {
        set<int> st = {1};
        while (st.size() < 4) st.insert(2 + (int)(rng() % 14));
        vector<int> c(st.begin(), st.end());
        int limit = c[2] + c[3];
        vector<int> best(limit + 1, INT_MAX);
        best[0] = 0;
        bool ok = true;
        for (int x = 1; x <= limit; ++x) {
            for (int coin : c) if (coin <= x) best[x] = min(best[x], best[x - coin] + 1);
            int g = 0, rest = x;
            for (int j = 3; j >= 0; --j) { g += rest / c[j]; rest %= c[j]; }
            if (g > best[x]) ok = false;
        }
        ++coinSets;
        coinOk += ok;
    }
    printf("whole-item bags: %d random instances, density rule optimal in %d (%.1f%%)\n", bagSets, bagOk, 100.0 * bagOk / bagSets);
    printf("coin sets: %d random sets of four coins, the cashier is always optimal for %d (%.1f%%)\n", coinSets, coinOk, 100.0 * coinOk / coinSets);
}
