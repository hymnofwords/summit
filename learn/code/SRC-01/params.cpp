// SRC-01.06: fix one parameter by trying every value, then the rest is easy.
#include <bits/stdc++.h>
using namespace std;

// [region best-depot]
// Houses stand at whole-number positions on a road. Where should one depot go to minimise
// the total walking distance? Fix the depot position, and the cost is a plain sum.
pair<long long, int> bestDepot(const vector<int>& houses, int roadLength) {
    long long bestCost = LLONG_MAX;
    int bestPosition = -1;
    for (int depot = 0; depot <= roadLength; ++depot) {     // the parameter we fix
        long long cost = 0;
        for (int h : houses) cost += abs(h - depot);        // with the parameter fixed, this is easy
        if (cost < bestCost) { bestCost = cost; bestPosition = depot; }
    }
    return {bestCost, bestPosition};
}
// [endregion]

// [region longest-window]
// Longest block of consecutive numbers (all >= 0) whose sum is at most `limit`.
// Fix both ends, read the sum from prefix sums: n * n / 2 candidates, one step each.
int longestWindow(const vector<int>& a, long long limit) {
    int n = a.size();
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
    int best = 0;
    for (int start = 0; start < n; ++start)
        for (int end = start; end < n; ++end)               // the block is a[start .. end]
            if (prefix[end + 1] - prefix[start] <= limit) best = max(best, end - start + 1);
    return best;
}
// [endregion]

int main() {
    vector<int> houses = {1, 2, 6, 9, 10};
    cout << "| depot at | total walk |\n|---:|---:|\n";
    for (int x = 0; x <= 12; ++x) {
        long long c = 0;
        for (int h : houses) c += abs(h - x);
        cout << "| " << x << " | " << c << " |\n";
    }
    auto best = bestDepot(houses, 12);
    cout << "\nbest depot " << best.second << " with total walk " << best.first << "\n";
    assert(best.first == 16 && best.second == 6);
    // Trying only the house positions finds the same cost.
    mt19937 rng(20261226);
    for (int t = 0; t < 2000; ++t) {
        int m = 1 + rng() % 7;
        vector<int> h(m);
        for (int& x : h) x = rng() % 21;
        long long onlyHouses = LLONG_MAX;
        for (int cand : h) {
            long long c = 0;
            for (int y : h) c += abs(y - cand);
            onlyHouses = min(onlyHouses, c);
        }
        assert(bestDepot(h, 20).first == onlyHouses);
    }
    cout << "trying only the house positions gives the same minimum on 2000 random roads\n\n";
    vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    cout << "numbers 3 1 4 1 5 9 2 6\n\n| limit | longest block |\n|---:|---:|\n";
    for (long long limit : {0, 1, 5, 9, 12, 20, 100}) cout << "| " << limit << " | " << longestWindow(a, limit) << " |\n";
    assert(longestWindow(a, 9) == 4 && longestWindow(a, 100) == 8 && longestWindow(a, 0) == 0);
}
