#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll limit;
    cin >> n >> limit;
    vector<ll> a(n);
    for (ll& t : a) cin >> t;
    sort(a.begin(), a.end());
    int best = 0;
    ll cost = 0;
    do {
        ll now = 0, p = 0;
        int k = 0;
        for (ll t : a) {
            if (now + t > limit) break;
            now += t, p += now, ++k;
        }
        if (k > best || (k == best && p < cost)) best = k, cost = p;
    } while (next_permutation(a.begin(), a.end()));
    cout << best << " " << cost << "\n";
}
