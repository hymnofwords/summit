#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long cap;
    cin >> n >> cap;
    vector<pair<long long, long long>> a(n);
    for (auto& [w, v] : a) cin >> w >> v;
    long long best = 0;
    for (int s = 0; s < (1 << n); ++s) {
        long long w = 0, v = 0;
        for (int i = 0; i < n; ++i) if (s >> i & 1) w += a[i].first, v += a[i].second;
        if (w <= cap) best = max(best, v);
    }
    cout << best << "\n";
}
