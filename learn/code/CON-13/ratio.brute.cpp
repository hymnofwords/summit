#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<array<ll, 3>> p(n);
    for (auto& q : p) cin >> q[0] >> q[1] >> q[2];
    vector<int> o(n);
    iota(o.begin(), o.end(), 0);
    ll best = LLONG_MIN;
    do {
        ll now = 0, total = 0;
        for (int i : o) now += p[i][2], total += p[i][0] - p[i][1] * now;
        best = max(best, total);
    } while (next_permutation(o.begin(), o.end()));
    cout << best << "\n";
}
