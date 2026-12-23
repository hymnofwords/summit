// Brute force: every subset.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long m;
    cin >> n >> m;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long s = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s += a[i];
        if (s % m == 0) ++count;
    }
    cout << count % 998244353 << "\n";
}
