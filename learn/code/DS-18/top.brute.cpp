#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> parent(n);
    for (int v = 1; v < n; v++) cin >> parent[v];
    vector<long long> w(n), down(n);
    for (auto& x : w) cin >> x;
    auto answer = [&] {
        long long best = down[0] = w[0];
        for (int v = 1; v < n; v++) best = max(best, down[v] = down[parent[v]] + w[v]);
        cout << best << '\n';
    };
    answer();
    while (q--) {
        int v; long long x;
        cin >> v >> x;
        w[v] = x;
        answer();
    }
}
