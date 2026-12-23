#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, T;
    cin >> n >> m >> T;
    vector<string> g(n);
    for (auto& r : g) cin >> r;
    for (int s = 1; s <= min(n, m); ++s)                  // try every size, count every square flower by flower
        for (int i = 0; i + s <= n; ++i)
            for (int j = 0; j + s <= m; ++j) {
                int c = 0;
                for (int a = 0; a < s; ++a) for (int b = 0; b < s; ++b) c += g[i + a][j + b] == '1';
                if (c >= T) { cout << s << "\n"; return 0; }
            }
    cout << -1 << "\n";
}
