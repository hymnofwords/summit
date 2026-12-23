#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<set<int>> c(m);
    for (auto& s : c) { int k; cin >> k; while (k--) { int l; cin >> l; s.insert(l); } }
    // recursive search: variables n down to 1, false first, so numbers come out in increasing order
    vector<int> value(n + 1);
    function<long long(int)> go = [&](int v) -> long long {
        if (v == 0) {
            for (auto& s : c) {
                bool ok = false;
                for (int i = 1; i <= n; ++i) if (s.count(value[i] ? i : -i)) ok = true;
                if (!ok) return -1;
            }
            long long r = 0;
            for (int i = 1; i <= n; ++i) r |= (long long)value[i] << (i - 1);
            return r;
        }
        for (int b = 0; b < 2; ++b) { value[v] = b; long long r = go(v - 1); if (r >= 0) return r; }
        return -1;
    };
    cout << go(n) << "\n";
}
