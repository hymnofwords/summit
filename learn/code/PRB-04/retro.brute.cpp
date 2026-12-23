#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    string r(n, 'D');
    for (int round = 0; round <= n + 1; ++round) {
        string next = r;
        for (int v = 0; v < n; ++v) {
            bool anyL = false, allW = true;
            for (auto [a, b] : e)
                if (a == v) anyL |= r[b] == 'L', allW &= r[b] == 'W';
            next[v] = anyL ? 'W' : allW ? 'L' : 'D';
        }
        r = next;
    }
    cout << r << "\n";
}
