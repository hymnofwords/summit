#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, int>> e(m);
    for (auto& [a, b, col] : e) {
        char c;
        cin >> a >> b >> c;
        col = c == 'B';
    }
    if (n == 1) { cout << 0 << "\n"; return 0; }
    set<pair<int, int>> now{{1, 2}};              // 2 means no road walked yet
    for (int len = 1; len <= 2 * n + 2; ++len) {
        set<pair<int, int>> next;
        for (auto [v, last] : now)
            for (auto [a, b, col] : e)
                if (a == v && col != last) next.insert({b, col});
        for (auto [v, last] : next)
            if (v == n) { cout << len << "\n"; return 0; }
        now = next;
    }
    cout << -1 << "\n";
}
