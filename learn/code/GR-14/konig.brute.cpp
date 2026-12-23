#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int left, right, m;
    cin >> left >> right >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    int best = left + right, independent = 0;
    for (int mask = 0; mask < (1 << (left + right)); ++mask) {
        bool cover = true, indep = true;
        for (auto [a, b] : e) {
            bool x = mask >> a & 1, y = mask >> (left + b) & 1;
            cover &= x || y;
            indep &= !(x && y);
        }
        if (cover) best = min(best, __builtin_popcount(mask));
        if (indep) independent = max(independent, __builtin_popcount(mask));
    }
    cout << best << " " << independent << "\n";
}
