// BITS-01.06: prefix xor, the cousin of prefix sums.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// [region build-prefix-xor]
// P[0] = 0 and P[i + 1] = P[i] ^ a[i]: the xor of the first i values.
vector<ull> prefixXor(const vector<ull>& a) {
    vector<ull> P(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) P[i + 1] = P[i] ^ a[i];
    return P;
}
// [endregion]

// [region range-xor]
// The xor of a[l .. r-1]: the first l values appear in both prefixes and cancel.
ull rangeXor(const vector<ull>& P, int l, int r) { return P[r] ^ P[l]; }
// [endregion]

// [region zero-xor-stretches]
// How many stretches have xor 0, and how long is the longest? A stretch [l, r) has xor 0 exactly when P[l] == P[r].
pair<long long, int> zeroXorStretches(const vector<ull>& a) {
    vector<ull> P = prefixXor(a);
    map<ull, int> seen, first;                 // how often each prefix value occurred, and where it first occurred
    long long count = 0;
    int longest = 0;
    for (int i = 0; i < (int)P.size(); ++i) {
        count += seen[P[i]];                   // pairs with every earlier equal prefix
        if (!first.count(P[i])) first[P[i]] = i;
        longest = max(longest, i - first[P[i]]);
        ++seen[P[i]];
    }
    return {count, longest};
}
// [endregion]

// [region xor-range-update]
// Many updates "xor x into every a[i] for l <= i <= r", then read the final array once.
struct XorUpdates {
    vector<ull> D;
    explicit XorUpdates(int n) : D(n + 1, 0) {}
    void apply(int l, int r, ull x) { D[l] ^= x; D[r + 1] ^= x; }       // like a difference array, with xor instead of + and -
    vector<ull> result() const {
        vector<ull> a(D.size() - 1);
        ull run = 0;
        for (size_t i = 0; i + 1 < D.size(); ++i) { run ^= D[i]; a[i] = run; }
        return a;
    }
};
// [endregion]

static string bits(ull x, int w) { string s; for (int i = w - 1; i >= 0; --i) s += ((x >> i) & 1) ? '1' : '0'; return s; }

int main() {
    vector<ull> a = {5, 3, 6, 2, 7, 1, 4};
    vector<ull> P = prefixXor(a);
    cout << "| i | a[i] | P[i + 1] (binary) | P[i + 1] |\n|---:|---:|---|---:|\n";
    for (size_t i = 0; i < a.size(); ++i) cout << "| " << i << " | " << a[i] << " | " << bits(P[i + 1], 3) << " | " << P[i + 1] << " |\n";
    cout << "\n| range | by loop | by prefixes |\n|---|---:|---|\n";
    for (auto lr : vector<pair<int, int>>{{0, 7}, {1, 4}, {2, 6}, {3, 3}, {4, 5}}) {
        ull loop = 0;
        for (int i = lr.first; i < lr.second; ++i) loop ^= a[i];
        cout << "| [" << lr.first << ", " << lr.second << ") | " << loop << " | " << P[lr.second] << " ^ " << P[lr.first] << " = " << rangeXor(P, lr.first, lr.second) << " |\n";
        assert(loop == rangeXor(P, lr.first, lr.second));
    }
    cout << "\n";

    vector<ull> z = {3, 5, 6, 3, 5, 6, 1};
    vector<ull> PZ = prefixXor(z);
    cout << "Prefix values of 3 5 6 3 5 6 1:";
    for (ull v : PZ) cout << " " << v;
    auto zs = zeroXorStretches(z);
    cout << "\n\nStretches with xor 0: " << zs.first << ", longest length " << zs.second << ".\n\n";
    assert(zs.first == 5 && zs.second == 6);

    XorUpdates up(8);
    struct Op { int l, r; ull x; };
    vector<Op> ops = {{1, 4, 5}, {3, 6, 3}, {0, 7, 8}};
    for (auto& o : ops) up.apply(o.l, o.r, o.x);
    auto fin = up.result();
    cout << "Three updates on 8 cells that start at 0: xor 5 on cells 1..4, xor 3 on cells 3..6, xor 8 on cells 0..7.\n\n| cell | ";
    for (int i = 0; i < 8; ++i) cout << i << " | ";
    cout << "\n|---|---|---|---|---|---|---|---|---|\n| value | ";
    for (ull v : fin) cout << v << " | ";
    cout << "\n| D | ";
    for (int i = 0; i < 8; ++i) cout << up.D[i] << " | ";
    cout << "\n\n";
    assert((fin == vector<ull>{8, 13, 13, 14, 14, 11, 11, 8}));

    mt19937_64 rng(19);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 12;
        vector<ull> v(n);
        for (ull& x : v) x = rng() % 8;
        auto Pv = prefixXor(v);
        long long cnt = 0;
        int lg = 0;
        for (int l = 0; l < n; ++l) {
            ull x = 0;
            for (int r = l; r < n; ++r) {
                x ^= v[r];
                assert(rangeXor(Pv, l, r + 1) == x);
                if (x == 0) { ++cnt; lg = max(lg, r - l + 1); }
            }
        }
        auto res = zeroXorStretches(v);
        assert(res.first == cnt && res.second == lg);
        XorUpdates u(n);
        vector<ull> ref(n, 0);
        for (int k = 0; k < 6; ++k) {
            int l = rng() % n, r = l + rng() % (n - l);
            ull x = rng() % 16;
            u.apply(l, r, x);
            for (int i = l; i <= r; ++i) ref[i] ^= x;
        }
        assert(u.result() == ref);
    }
    cout << "Range xors, zero-xor stretches and xor updates matched double loops on 3000 random arrays.\n";
}
