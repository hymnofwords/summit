#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long limit;
    cin >> n >> limit;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long best = 0;
    for (int s = 0; s < (1 << n); ++s) {
        long long t = 0;
        for (int i = 0; i < n; ++i) if (s >> i & 1) t += a[i];
        if (t <= limit) best = max(best, t);
    }
    cout << best << "\n";
}
