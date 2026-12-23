// Try every split; a good one must exist.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v;
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<int> bal(n);
        for (auto [u, v] : e) {
            int d = ((mask >> (u - 1)) & 1) == ((mask >> (v - 1)) & 1) ? 1 : -1;
            bal[u - 1] += d, bal[v - 1] += d;
        }
        if (ranges::all_of(bal, [](int b) { return b <= 0; })) { puts("YES"); return 0; }
    }
    puts("NO");
}
