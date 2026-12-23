#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) e.push_back({i, j});
    ll count = 0;
    for (int mask = 0; mask < (1 << e.size()); ++mask) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        int parts = n;
        for (size_t i = 0; i < e.size(); ++i)
            if (mask >> i & 1) {
                int a = f(e[i].first), b = f(e[i].second);
                if (a != b) p[a] = b, --parts;
            }
        count += parts == 1;
    }
    cout << count << "\n";
}
