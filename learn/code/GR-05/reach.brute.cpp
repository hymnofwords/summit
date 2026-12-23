// Brute force: flood fill from the start over the roads that are cheap enough.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<array<int, 3>> e(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    while (q--) {
        int v, D;
        cin >> v >> D;
        vector<bool> seen(n + 1, false);
        seen[v] = true;
        for (bool ch = true; ch;) {
            ch = false;
            for (auto [a, b, w] : e)
                if (w <= D && seen[a] != seen[b]) seen[a] = seen[b] = true, ch = true;
        }
        cout << count(seen.begin(), seen.end(), true) << "\n";
    }
}
