// SRC-01.07: a slow search that checks a quick idea, and finds patterns on small inputs.
#include <bits/stdc++.h>
using namespace std;

// [region greedy-coins]
// The quick idea: always take the largest coin that still fits.
int greedyCoins(const vector<int>& coins, int target) {     // coins sorted from largest to smallest
    int count = 0;
    for (int c : coins) {
        count += target / c;
        target %= c;
    }
    return target == 0 ? count : -1;
}
// [endregion]

// [region brute-coins]
// The slow truth: try every number of each coin.
int bruteCoins(const vector<int>& coins, int index, int target) {
    if (index == (int)coins.size()) return target == 0 ? 0 : -1;
    int best = -1;
    for (int used = 0; used * coins[index] <= target; ++used) {
        int rest = bruteCoins(coins, index + 1, target - used * coins[index]);
        if (rest != -1 && (best == -1 || used + rest < best)) best = used + rest;
    }
    return best;
}
// [endregion]

// [region adjacent-ones]
// How many binary strings of length n have no two neighbouring 1s? Look at every string.
long long noAdjacentOnes(int n) {
    long long count = 0;
    for (int mask = 0; mask < (1 << n); ++mask)
        if ((mask & (mask >> 1)) == 0) ++count;     // a 1 next to a 1 would survive the shift
    return count;
}
// [endregion]

int main() {
    vector<int> coins = {4, 3, 1};
    cout << "coins 4, 3, 1\n\n| target | greedy | brute force | agree |\n|---:|---:|---:|:---:|\n";
    int firstBad = -1;
    for (int t = 1; t <= 12; ++t) {
        int g = greedyCoins(coins, t), b = bruteCoins(coins, 0, t);
        if (g != b && firstBad < 0) firstBad = t;
        cout << "| " << t << " | " << g << " | " << b << " | " << (g == b ? "yes" : "NO") << " |\n";
    }
    cout << "\nfirst target where the quick idea fails: " << firstBad << "\n\n";
    assert(firstBad == 6);
    vector<int> usual = {25, 10, 5, 1};
    for (int t = 0; t <= 60; ++t) assert(greedyCoins(usual, t) == bruteCoins(usual, 0, t));
    cout << "with coins 25, 10, 5, 1 greedy and brute force agree for every target from 0 to 60\n\n";
    cout << "| n | strings with no two neighbouring 1s |\n|---:|---:|\n";
    vector<long long> f;
    for (int n = 1; n <= 14; ++n) {
        f.push_back(noAdjacentOnes(n));
        cout << "| " << n << " | " << f.back() << " |\n";
    }
    for (int n = 3; n <= 14; ++n) assert(f[n - 1] == f[n - 2] + f[n - 3]);
    for (int n = 15; n <= 20; ++n) {
        f.push_back(noAdjacentOnes(n));
        assert(f[n - 1] == f[n - 2] + f[n - 3]);
    }
    cout << "\neach value is the sum of the two before it, checked for n up to 20\n";
}
