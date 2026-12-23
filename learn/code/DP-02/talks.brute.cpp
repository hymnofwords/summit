// Brute force: every subset, all pairs must be compatible.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long g;
    cin >> n >> g;
    vector<long long> s(n), e(n), p(n);
    for (int i = 0; i < n; ++i) cin >> s[i] >> e[i] >> p[i];
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        long long sum = 0;
        for (int i = 0; i < n && ok; ++i) {
            if (!(mask >> i & 1)) continue;
            sum += p[i];
            for (int j = i + 1; j < n; ++j)
                if ((mask >> j & 1) && !(e[i] + g <= s[j] || e[j] + g <= s[i])) { ok = false; break; }
        }
        if (ok) best = max(best, sum);
    }
    cout << best << "\n";
}
