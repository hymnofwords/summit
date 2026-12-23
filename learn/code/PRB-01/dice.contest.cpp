#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    int n, lo, hi;
    cin >> n >> lo >> hi;
    // [region snippet]
    array<long long, 121> w{};
    w[0] = 1;
    long long all = 1;
    for (int d = 1; d <= n; ++d, all *= 6)
        for (int s = 6 * d; s >= 0; --s) {             // downwards: each die is added once
            long long v = 0;
            for (int f = 1; f <= 6 && f <= s; ++f) v += w[s - f];
            w[s] = v;
        }
    long long good = 0;
    for (int s = max(lo, 0); s <= min(hi, 6 * n); ++s) good += w[s];
    // [endregion]
    cout << fraction(good, all) << "\n";
}
