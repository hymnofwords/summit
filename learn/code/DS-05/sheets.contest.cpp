// Sheets of glass, contest version: sweep the rows with a 1D difference array of columns.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q, t;
    scanf("%d %d %d %d", &n, &m, &q, &t);
    vector<array<int, 4>> sh(q);
    for (auto& s : sh) scanf("%d %d %d %d", &s[0], &s[1], &s[2], &s[3]);
    // [region snippet]
    // Row events: a sheet starts adding on row r1 and stops after row r2. A 1D difference array over the columns
    // holds the active sheets; it is turned into counts once for every row.
    vector<vector<array<int, 3>>> events(n + 2);       // events[row] = {c1, c2, +1 or -1}
    for (auto& s : sh) { events[s[0]].push_back({s[1], s[3], +1}); events[s[2] + 1].push_back({s[1], s[3], -1}); }
    vector<int> diff(m + 2, 0);
    long long count = 0;
    for (int i = 1; i <= n; ++i) {
        for (auto& e : events[i]) { diff[e[0]] += e[2]; diff[e[1] + 1] -= e[2]; }
        int cover = 0;
        for (int j = 1; j <= m; ++j) { cover += diff[j]; count += cover >= t; }
    }
    // [endregion]
    printf("%lld\n", count);
}
