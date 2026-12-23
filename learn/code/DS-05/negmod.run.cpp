#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Longest stretch whose sum is a multiple of m, with the C++ remainder used as it is and with the remainder fixed.
int longest(const vector<ll>& a, ll m, bool fix) {
    map<ll, int> first;
    first[0] = 0;
    ll bal = 0;
    int best = 0;
    for (int i = 1; i <= (int)a.size(); ++i) {
        bal += a[i - 1];
        ll r = fix ? ((bal % m) + m) % m : bal % m;
        auto it = first.find(r);
        if (it == first.end()) first[r] = i; else best = max(best, i - it->second);
    }
    return best;
}
int brute(const vector<ll>& a, ll m) {
    int best = 0, n = (int)a.size();
    for (int l = 0; l < n; ++l) { ll s = 0; for (int r = l; r < n; ++r) { s += a[r]; if (s % m == 0) best = max(best, r - l + 1); } }
    return best;
}
int main() {
    printf("C++ gives -7 %% 3 = %d and 7 %% 3 = %d, although both leave the same distance to a multiple of 3 on a clock.\n\n", -7 % 3, 7 % 3);
    mt19937_64 rng(4242);
    printf("| numbers allowed | random cases | wrong with the plain `%%` | wrong with the fixed remainder |\n|---|---:|---:|---:|\n");
    for (int lowest : {0, -1, -9}) {
        int cases = 20000, wrongPlain = 0, wrongFixed = 0;
        for (int t = 0; t < cases; ++t) {
            int n = 1 + rng() % 10;
            ll m = 2 + rng() % 6;
            vector<ll> a(n);
            for (ll& x : a) x = lowest + (ll)(rng() % (10 - lowest));
            int want = brute(a, m);
            wrongPlain += longest(a, m, false) != want;
            wrongFixed += longest(a, m, true) != want;
        }
        printf("| from %d to 9 | %d | %d | %d |\n", lowest, cases, wrongPlain, wrongFixed);
    }
}
