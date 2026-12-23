// Brute force: keep marking a task as finished when every requirement of it is finished, until nothing changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    vector<bool> done(n + 1, false);
    for (bool changed = true; changed;) {
        changed = false;
        for (int v = 1; v <= n; ++v) {
            if (done[v]) continue;
            bool ok = true;
            for (auto [a, b] : e)
                if (b == v && !done[a]) ok = false;
            if (ok) done[v] = true, changed = true;
        }
    }
    cout << count(done.begin() + 1, done.end(), true) << "\n";
}
