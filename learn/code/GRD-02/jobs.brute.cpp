#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> d(n), p(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &d[i], &p[i]);
    ll best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<ll> dues;
        ll pay = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { dues.push_back(d[i]); pay += p[i]; }
        sort(dues.begin(), dues.end());
        bool ok = true;
        for (size_t k = 0; k < dues.size(); ++k) if (dues[k] < (ll)k + 1) ok = false;   // the k-th earliest chosen job needs slot k + 1 or later
        if (ok) best = max(best, pay);
    }
    printf("%lld\n", best);
}
