#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 4>> road(m);
    for (auto& r : road) cin >> r[0] >> r[1] >> r[2] >> r[3];      // from, to, width, length
    int bestWide = -1;
    long long bestLen = 0;
    vector<char> seen(n + 1, 0);
    function<void(int, int, long long)> go = [&](int v, int wide, long long len) {
        if (v == n) {
            if (wide > bestWide || (wide == bestWide && len < bestLen)) bestWide = wide, bestLen = len;
            return;
        }
        for (auto [a, b, w, l] : road)
            if (a == v && !seen[b]) seen[b] = 1, go(b, min(wide, w), len + l), seen[b] = 0;
    };
    seen[1] = 1;
    go(1, INT_MAX, 0);
    if (bestWide < 0) cout << -1 << "\n";
    else cout << bestWide << " " << bestLen << "\n";
}
