// Brute force: try every set of roads to raise by 1; the cheapest network must keep its cost and be unique.
#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<array<int, 3>> e;
// returns {least total of a spanning tree, number of spanning trees with that total}
pair<long long, int> trees(const vector<int>& w) {
    long long best = LLONG_MAX;
    int count = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        if (__builtin_popcount(mask) != n - 1) continue;
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
        bool tree = true;
        long long t = 0;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) {
                int x = find(e[i][0]), y = find(e[i][1]);
                if (x == y) tree = false;
                p[x] = y;
                t += w[i];
            }
        if (!tree) continue;
        if (t < best) best = t, count = 1;
        else if (t == best) ++count;
    }
    return {best, count};
}
int main() {
    cin >> n >> m;
    e.resize(m);
    for (auto& [a, b, w] : e) cin >> a >> b >> w;
    vector<int> w0(m);
    for (int i = 0; i < m; ++i) w0[i] = e[i][2];
    long long base = trees(w0).first;
    int answer = m;
    for (int raise = 0; raise < (1 << m); ++raise) {
        vector<int> w = w0;
        for (int i = 0; i < m; ++i)
            if (raise >> i & 1) ++w[i];
        auto [t, c] = trees(w);
        if (t == base && c == 1) answer = min(answer, __builtin_popcount(raise));
    }
    cout << answer << "\n";
}
