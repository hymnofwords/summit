#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> e(n);
    for (auto& [a, b] : e) cin >> a >> b;
    for (int mask = 0; mask < (1 << n); ++mask) {
        set<int> shown;
        for (int i = 0; i < n; ++i) shown.insert((mask >> i) & 1 ? e[i].second : e[i].first);
        if (int(shown.size()) == n) { puts("YES"); return 0; }
    }
    puts("NO");
}
