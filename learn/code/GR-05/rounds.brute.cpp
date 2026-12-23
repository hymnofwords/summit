// Brute force: keep a label for every town and relabel by hand after every round.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> r(m);
    for (auto& [a, b, w] : r) cin >> a >> b >> w;
    vector<int> lab(n + 1);
    iota(lab.begin(), lab.end(), 0);
    int rounds = 0;
    long long cost = 0;
    for (;;) {
        set<int> labels(lab.begin() + 1, lab.end());
        if (labels.size() == 1) break;
        set<int> chosen;                                    // indices of roads chosen by some group
        for (int g : labels) {
            int best = -1;
            for (int i = 0; i < m; ++i) {
                bool ina = lab[r[i][0]] == g, inb = lab[r[i][1]] == g;
                if (ina == inb) continue;
                if (best < 0 || r[i][2] < r[best][2]) best = i;
            }
            if (best >= 0) chosen.insert(best);
        }
        if (chosen.empty()) {
            puts("-1");
            return 0;
        }
        for (int i : chosen) {
            int x = lab[r[i][0]], y = lab[r[i][1]];
            if (x == y) continue;
            for (int v = 1; v <= n; ++v)
                if (lab[v] == y) lab[v] = x;
            cost += r[i][2];
        }
        ++rounds;
    }
    printf("%d %lld\n", rounds, cost);
}
