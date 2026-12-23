#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    int k, j;
    cin >> k >> j;
    // [region snippet]
    long long total = 0, bad = 0, mine = 0;
    for (int i = 1; i <= k; ++i) {
        long long w, d;
        cin >> w >> d;
        total += w * 100;
        bad += w * d;
        if (i == j) mine = w * d;
    }
    // [endregion]
    cout << fraction(bad, total) << " " << (bad ? fraction(mine, bad) : "-1") << "\n";
}
