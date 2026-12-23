#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Closest subset sum to T = 20 for 7, -2, 11, 5, 3, 9: all sums of each half, then one partner for each.
vector<ll> sums(vector<ll> a) { vector<ll> s = {0}; for (ll x : a) { size_t n = s.size(); for (size_t i = 0; i < n; ++i) s.push_back(s[i] + x); } sort(s.begin(), s.end()); return s; }
string show(const vector<ll>& v) { string r; for (ll x : v) r += (r.empty() ? "" : ", ") + to_string(x); return r; }
int main() {
    vector<ll> a = {7, -2, 11, 5, 3, 9};
    ll T = 20;
    auto L = sums({7, -2, 11}), R = sums({5, 3, 9});
    printf("left half {7, -2, 11}: %s\n\nright half {5, 3, 9}: %s\n\n", show(L).c_str(), show(R).c_str());
    printf("| left sum | wanted from the right | nearest right sums | best total | distance to 20 |\n|---:|---:|:---:|---:|---:|\n");
    ll best = LLONG_MAX;
    for (ll s : L) {
        ll want = T - s; auto it = lower_bound(R.begin(), R.end(), want);
        ll lo = it == R.begin() ? LLONG_MIN : *(it - 1), hi = it == R.end() ? LLONG_MAX : *it;
        ll pick = (hi == LLONG_MAX || (lo != LLONG_MIN && want - lo <= hi - want)) ? lo : hi;
        string near = (lo == LLONG_MIN ? string("none") : to_string(lo)) + " and " + (hi == LLONG_MAX ? string("none") : to_string(hi));
        printf("| %lld | %lld | %s | %lld | %lld |\n", s, want, near.c_str(), s + pick, llabs(s + pick - T));
        best = min(best, llabs(s + pick - T));
    }
    printf("\nclosest distance: %lld\n", best);
}
