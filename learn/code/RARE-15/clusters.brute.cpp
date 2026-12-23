#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// largest-first search over vertex subsets: a subset is strong if every split of it costs at least k
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<ll>> w(n, vector<ll>(n, 0));
    while (m--) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        if (a != b) w[a][b] += c, w[b][a] += c;
    }
    ll k;
    cin >> k;
    vector<char> strong(1 << n, 0);
    for (int set = 1; set < (1 << n); ++set) {
        bool ok = true;
        for (int part = (set - 1) & set; part && ok; part = (part - 1) & set) {
            ll s = 0;
            for (int a = 0; a < n; ++a)
                for (int b = 0; b < n; ++b)
                    if ((part >> a & 1) && ((set ^ part) >> b & 1)) s += w[a][b];
            ok = s >= k;
        }
        strong[set] = ok;
    }
    int left = (1 << n) - 1, groups = 0;
    while (left) {
        int pick = 0;
        for (int set = left; set; set = (set - 1) & left)
            if (strong[set] && __builtin_popcount(set) > __builtin_popcount(pick)) pick = set;
        left ^= pick, ++groups;
    }
    cout << groups << "\n";
}
