#include <bits/stdc++.h>
using namespace std;

// [region solve]
using Edge = pair<int, int>;

// O(n log n). Largest degrees first; each town hands its spare slots to the next new towns.
bool build(const vector<int>& d, vector<Edge>& out) {
    out.clear();
    int n = ssize(d);
    if (n == 1) return d[0] == 0;
    if (ranges::min(d) < 1 || accumulate(d.begin(), d.end(), 0LL) != 2LL * n - 2) return false;
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    ranges::sort(order, greater{}, [&](int v) { return d[v]; });
    int child = 1;                                  // next town not yet connected
    for (int i = 0; i < n; ++i)
        for (int need = d[order[i]] - (i > 0); need > 0; --need)
            out.push_back({order[i], order[child++]});
    return true;
}
// [endregion]

#ifndef NO_MAIN
int main() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int& x : d) cin >> x;
    vector<Edge> out;
    if (!build(d, out)) { puts("NO"); return 0; }
    puts("YES");
    for (auto [u, v] : out) printf("%d %d\n", u + 1, v + 1);
}
#endif
