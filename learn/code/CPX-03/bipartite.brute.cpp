#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, R, m;
    cin >> L >> R >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, b = b - 1 + L;
    int n = L + R, cover = n, indep = 0;
    for (int s = 0; s < (1 << n); ++s) {
        bool covers = true, independent = true;
        for (auto [a, b] : e) {
            if (!(s >> a & 1) && !(s >> b & 1)) covers = false;
            if ((s >> a & 1) && (s >> b & 1)) independent = false;
        }
        if (covers) cover = min(cover, __builtin_popcount(s));
        if (independent) indep = max(indep, __builtin_popcount(s));
    }
    cout << cover << " " << indep << "\n";
}
