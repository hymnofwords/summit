// Reference for parking.teach.cpp: scan the spots from p.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> h(n); for (auto& v : h) cin >> v;
    vector<bool> taken(n, false);
    int q; cin >> q;
    while (q--) {
        string kind; cin >> kind;
        if (kind == "arrive") {
            long long x; int p; cin >> x >> p; int ans = -1;
            for (int i = p; i < n; i++) if (!taken[i] && h[i] >= x) { ans = i; break; }
            if (ans != -1) taken[ans] = true;
            cout << ans << '\n';
        } else { int i; cin >> i; taken[i] = false; }
    }
}
