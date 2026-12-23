#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<ll>> version{vector<ll>(n, 0)};
    while (q--) {
        int type, v;
        cin >> type >> v;
        if (type == 1) {
            int pos;
            ll d;
            cin >> pos >> d;
            auto a = version[v];
            a[pos - 1] += d;
            version.push_back(a);
        } else {
            int a, b;
            cin >> a >> b;
            ll s = 0;
            for (int i = a - 1; i < b; ++i) s += version[v][i];
            cout << s << "\n";
        }
    }
}
