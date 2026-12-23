// DS-02.01: prefix sums and O(1) range sums.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region build-prefix]
// P[i] = a[0] + ... + a[i-1], so P[0] = 0 and P has n + 1 entries. One slot of padding removes every special case.
vector<ll> buildPrefix(const vector<ll>& a) {
    vector<ll> P(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) P[i + 1] = P[i] + a[i];
    return P;
}
// [endregion]

// [region range-sum]
// The sum of a[l] .. a[r-1] (half-open: l included, r excluded) is P[r] - P[l]. Two reads, one subtraction.
ll rangeSum(const vector<ll>& P, int l, int r) { return P[r] - P[l]; }
// With 1-based inclusive ends [l, r] and P stored as above: P[r] - P[l - 1].
ll rangeSumInclusive(const vector<ll>& P, int l, int r) { return P[r + 1] - P[l]; }   // 0-based inclusive
// [endregion]

// [region split-points]
// Positions k (1 <= k < n) where the first k values add up to the same as the rest: P[k] == P[n] - P[k].
vector<int> balancedSplits(const vector<ll>& P) {
    vector<int> out;
    int n = (int)P.size() - 1;
    for (int k = 1; k < n; ++k)
        if (P[k] == P.back() - P[k]) out.push_back(k);
    return out;
}
// [endregion]

// [region invertible-ops]
// Prefix tables need an operation that can be undone. Sum is undone by subtraction, xor by xor.
vector<unsigned> buildXorPrefix(const vector<unsigned>& a) {
    vector<unsigned> X(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) X[i + 1] = X[i] ^ a[i];
    return X;
}
unsigned rangeXor(const vector<unsigned>& X, int l, int r) { return X[r] ^ X[l]; }      // half-open [l, r)
// A running maximum cannot be undone: knowing max(a[0..r)) and max(a[0..l)) does not give max(a[l..r)).
// [endregion]

int main() {
    vector<ll> a = {2, 5, 1, 7, 3, 4, 6, 2};
    vector<ll> P = buildPrefix(a);
    cout << "| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n| a[i] |";
    for (ll x : a) cout << " " << x << " |";
    cout << " – |\n| P[i] |";
    for (ll p : P) cout << " " << p << " |";
    cout << "\n\n";
    assert(P.back() == 30 && P[3] == 8 && P[7] == 28);
    assert(rangeSum(P, 3, 7) == 20);                 // 7 + 3 + 4 + 6
    assert(rangeSumInclusive(P, 3, 6) == 20);

    cout << "| range | by loop | by prefix |\n|---|---:|---:|\n";
    for (auto [l, r] : vector<pair<int, int>>{{0, 8}, {3, 7}, {2, 3}, {5, 5}, {0, 1}}) {
        ll loop = 0;
        for (int i = l; i < r; ++i) loop += a[i];
        assert(loop == rangeSum(P, l, r));
        cout << "| [" << l << ", " << r << ") | " << loop << " | " << P[r] << " - " << P[l] << " = " << rangeSum(P, l, r) << " |\n";
    }
    cout << "\n";

    mt19937_64 rng(31);
    for (int t = 0; t < 1000; ++t) {
        int n = rng() % 30;
        vector<ll> b(n);
        for (ll& x : b) x = (ll)(rng() % 41) - 20;
        vector<ll> Q = buildPrefix(b);
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) {
                ll s = 0;
                for (int i = l; i < r; ++i) s += b[i];
                assert(rangeSum(Q, l, r) == s);
            }
        vector<int> sp = balancedSplits(Q);
        vector<int> check;
        for (int k = 1; k < n; ++k) {
            ll left = 0, right = 0;
            for (int i = 0; i < k; ++i) left += b[i];
            for (int i = k; i < n; ++i) right += b[i];
            if (left == right) check.push_back(k);
        }
        assert(sp == check);
    }
    cout << "Range sums matched a loop on every range of 1000 random arrays.\n\n";

    vector<ll> c = {2, 1, 3, 0, 0, 3, 1, 2};
    vector<ll> PC = buildPrefix(c);
    vector<int> sp = balancedSplits(PC);
    cout << "Array 2 1 3 0 0 3 1 2: total " << PC.back() << ", split points where both sides are equal:";
    for (int k : sp) cout << " " << k;
    cout << "\n\n";
    assert(sp == vector<int>({3, 4, 5}));

    vector<unsigned> u = {5, 9, 12, 3, 7, 7, 1};
    vector<unsigned> X = buildXorPrefix(u);
    cout << "| range | xor by loop | xor by prefix |\n|---|---:|---:|\n";
    for (auto [l, r] : vector<pair<int, int>>{{0, 7}, {1, 4}, {4, 6}, {2, 3}}) {
        unsigned loop = 0;
        for (int i = l; i < r; ++i) loop ^= u[i];
        assert(loop == rangeXor(X, l, r));
        cout << "| [" << l << ", " << r << ") | " << loop << " | " << X[r] << " ^ " << X[l] << " = " << rangeXor(X, l, r) << " |\n";
    }
    cout << "\n";

    ll big = 1000000000LL;
    vector<ll> huge(200000, big);
    cout << "200000 values of 10^9 give a prefix total of " << buildPrefix(huge).back() << ", which needs long long (int tops out at 2147483647).\n";
    assert(buildPrefix(huge).back() == 200000LL * big);
}
