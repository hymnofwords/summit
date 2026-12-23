#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// sum of phi(1..n) for large n: Du's sieve, using sum over d of Phi(n/d) = n(n+1)/2
struct PhiSum {
    vector<ll> small;
    unordered_map<ll, ll> memo;
    explicit PhiSum(int limit) : small(limit + 1) {
        iota(small.begin(), small.end(), 0);
        for (int p = 2; p <= limit; ++p)
            if (small[p] == p)
                for (int m = p; m <= limit; m += p) small[m] -= small[m] / p;
        for (int i = 1; i <= limit; ++i) small[i] += small[i - 1];
    }
    ll get(ll n) {
        if (n < (ll)small.size()) return small[n];
        auto it = memo.find(n);
        if (it != memo.end()) return it->second;
        ll total = n * (n + 1) / 2;
        for (ll l = 2, r; l <= n; l = r + 1) {                  // all d with the same n / d together
            r = n / (n / l);
            total -= (r - l + 1) * get(n / l);
        }
        return memo[n] = total;
    }
};
// [endregion]
int main() {
    ll n;
    int limit;
    cin >> n >> limit;
    PhiSum s(limit);
    cout << s.get(n) << "\n";
}
