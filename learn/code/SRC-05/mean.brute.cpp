#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, L;
    cin >> n >> L;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    double avg = -1e18;
    ll med = LLONG_MIN;
    for (int l = 0; l < n; ++l) for (int r = l + L; r <= n; ++r) {
        vector<ll> b(a.begin() + l, a.begin() + r);
        sort(b.begin(), b.end());
        avg = max(avg, (double)accumulate(b.begin(), b.end(), 0LL) / (r - l));
        med = max(med, b[(b.size() - 1) / 2]);
    }
    cout << fixed << setprecision(7) << avg << " " << med << "\n";
}
