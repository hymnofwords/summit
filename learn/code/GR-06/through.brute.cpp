// Brute force: exact route counts by memoised recursion on (town, have we visited c yet), reduced modulo only at the end.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
int n, m, c;
vector<vector<int>> out;
map<pair<int, bool>, u128> memo;
u128 routes(int u, bool seenC) {
    seenC = seenC || u == c;
    if (u == n) return seenC ? 1 : 0;
    auto key = make_pair(u, seenC);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    u128 total = 0;
    for (int v : out[u]) total += routes(v, seenC);
    return memo[key] = total;
}
int main() {
    cin >> n >> m >> c;
    out.assign(n + 1, {});
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        out[a].push_back(b);
    }
    cout << (long long)(routes(1, false) % 998244353) << "\n";
}
