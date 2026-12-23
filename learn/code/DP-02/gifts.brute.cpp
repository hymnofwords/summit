// Brute force: try every subset of gifts.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, C, F;
    cin >> n >> C >> F;
    vector<long long> w(n), v(n), f(n);
    for (int i = 0; i < n; ++i) cin >> w[i] >> v[i] >> f[i];
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sw = 0, sv = 0, sf = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sw += w[i], sv += v[i], sf += f[i];
        if (sw <= C && sf <= F) best = max(best, sv);
    }
    cout << best << "\n";
}
