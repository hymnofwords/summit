// Input: n lo hi. Output: chance that n six-sided dice sum to a value in [lo, hi], as a reduced fraction.
#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
// [region solve]
string sumInRange(int n, int lo, int hi) {
    vector<long long> ways(6 * n + 1, 0);
    ways[0] = 1;                                       // no dice: one way to make 0
    for (int die = 0; die < n; ++die) {
        vector<long long> next(6 * n + 1, 0);
        for (int s = 0; s <= 6 * die; ++s)
            for (int face = 1; face <= 6; ++face) next[s + face] += ways[s];
        ways = next;
    }
    long long good = 0, all = 0;
    for (int s = 0; s <= 6 * n; ++s) {
        all += ways[s];                                // ends at 6^n
        if (s >= lo && s <= hi) good += ways[s];
    }
    return fraction(good, all);
}
// [endregion]
int main() {
    int n, lo, hi;
    cin >> n >> lo >> hi;
    cout << sumInRange(n, lo, hi) << "\n";
}
