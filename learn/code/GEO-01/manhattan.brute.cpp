#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    long long best = 0;
    for (auto [a, b] : p)
        for (auto [c, d] : p) best = max(best, llabs(a - c) + llabs(b - d));
    cout << best << "\n";
}
