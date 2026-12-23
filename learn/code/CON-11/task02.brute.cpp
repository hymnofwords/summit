#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> road(m);
    for (auto& [a, b] : road) cin >> a >> b;
    vector<int> order(m);
    for (int& x : order) cin >> x;
    vector<char> open(m, 1);
    for (int closed = 0; closed <= m; ++closed) {
        if (closed) open[order[closed - 1] - 1] = 0;
        vector<char> seen(n + 1, 0);
        seen[1] = 1;
        for (int pass = 0; pass < n; ++pass)
            for (int i = 0; i < m; ++i)
                if (open[i] && (seen[road[i].first] || seen[road[i].second])) seen[road[i].first] = seen[road[i].second] = 1;
        if (!seen[n]) { cout << closed << "\n"; return 0; }
    }
}
