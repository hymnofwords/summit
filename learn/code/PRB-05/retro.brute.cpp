#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    // value within k moves, repeated until stable
    string res(n, 'D');
    for (int round = 0; round <= 2 * n + 2; ++round) {
        string next = res;
        for (int v = 0; v < n; ++v) {
            bool anyL = false, allW = true;
            for (int t : g[v]) anyL |= res[t] == 'L', allW &= res[t] == 'W';
            if (anyL) next[v] = 'W';
            else if (allW) next[v] = 'L';
        }
        res = next;
    }
    cout << res << "\n";
}
