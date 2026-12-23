// Brute force: for every limit, build the groups again from scratch.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, q;
    cin >> n >> m >> q;
    vector<array<int, 3>> e(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    for (int i = 0; i < q; ++i) {
        int T;
        cin >> T;
        vector<int> lab(n + 1);
        iota(lab.begin(), lab.end(), 0);
        for (bool ch = true; ch;) {
            ch = false;
            for (auto [a, b, w] : e)
                if (w <= T && lab[a] != lab[b]) lab[a] = lab[b] = min(lab[a], lab[b]), ch = true;
        }
        set<int> s(lab.begin() + 1, lab.end());
        cout << s.size() << (i + 1 < q ? ' ' : '\n');
    }
    if (q == 0) cout << "\n";
}
