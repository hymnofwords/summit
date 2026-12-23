// Brute force: at every step scan all roads for the cheapest one leaving the set; ties to the smaller far town.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> r(m);
    for (auto& [a, b, w] : r) cin >> a >> b >> w;
    vector<bool> in(n + 1, false);
    in[1] = true;
    vector<int> order = {1};
    for (;;) {
        int bw = INT_MAX, bv = -1;
        for (auto [a, b, w] : r)
            for (int s = 0; s < 2; ++s) {
                int u = s ? b : a, v = s ? a : b;
                if (in[u] && !in[v] && (w < bw || (w == bw && v < bv))) bw = w, bv = v;
            }
        if (bv < 0) break;
        in[bv] = true;
        order.push_back(bv);
    }
    for (size_t i = 0; i < order.size(); ++i) cout << order[i] << (i + 1 < order.size() ? ' ' : '\n');
}
