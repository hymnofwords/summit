// Brute force: every subset of tickets.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, P;
    cin >> n >> P;
    vector<long long> c(n), p(n);
    for (int i = 0; i < n; ++i) cin >> c[i] >> p[i];
    long long best = -1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sc = 0, sp = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sc += c[i], sp += p[i];
        if (sp >= P && (best < 0 || sc < best)) best = sc;
    }
    cout << best << "\n";
}
