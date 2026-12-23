// Snippets for DS-05 (prefix sums 2.0). Every region is shown in an article; main() checks them against plain loops.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region prefix2d]
// A grid with a table of rectangle sums from the top-left corner. pre[i][j] covers rows 0..i-1 and columns 0..j-1.
struct Prefix2D {
    vector<vector<ll>> pre;
    explicit Prefix2D(const vector<vector<ll>>& g) {
        int n = (int)g.size(), m = (int)g[0].size();
        pre.assign(n + 1, vector<ll>(m + 1, 0));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + g[i - 1][j - 1];
    }
    // Sum of the cells with row in [r1, r2] and column in [c1, c2], all inclusive and 0-based.
    ll sum(int r1, int c1, int r2, int c2) const {
        return pre[r2 + 1][c2 + 1] - pre[r1][c2 + 1] - pre[r2 + 1][c1] + pre[r1][c1];
    }
};
// [endregion]

// [region marks2d]
// Counting cells with a property is a sum of 0/1 marks: build the table from marks instead of values.
vector<vector<ll>> marksAbove(const vector<vector<ll>>& g, ll limit) {
    vector<vector<ll>> marks(g.size(), vector<ll>(g[0].size()));
    for (size_t i = 0; i < g.size(); ++i)
        for (size_t j = 0; j < g[0].size(); ++j) marks[i][j] = g[i][j] > limit;
    return marks;
}
// [endregion]

// [region diff1d]
// Range add in O(1): write the change at both ends, and run a prefix sum once at the end.
vector<ll> applyRangeAdds(int n, const vector<array<ll, 3>>& adds) {     // each add is {l, r, v}, 0-based inclusive
    vector<ll> d(n + 1, 0);
    for (auto [l, r, v] : adds) { d[l] += v; d[r + 1] -= v; }
    vector<ll> a(n);
    ll run = 0;
    for (int i = 0; i < n; ++i) { run += d[i]; a[i] = run; }
    return a;
}
// [endregion]

// [region diff2d]
// The same in two dimensions: four writes per rectangle, then a 2D prefix sum over the difference table.
struct Diff2D {
    int n, m;
    vector<vector<ll>> d;
    Diff2D(int n_, int m_) : n(n_), m(m_), d(n_ + 2, vector<ll>(m_ + 2, 0)) {}
    void add(int r1, int c1, int r2, int c2, ll v) {                      // 0-based inclusive rectangle
        d[r1][c1] += v;
        d[r1][c2 + 1] -= v;
        d[r2 + 1][c1] -= v;
        d[r2 + 1][c2 + 1] += v;
    }
    vector<vector<ll>> finish() const {
        vector<vector<ll>> a(n, vector<ll>(m, 0));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                a[i][j] = d[i][j] + (i ? a[i - 1][j] : 0) + (j ? a[i][j - 1] : 0) - (i && j ? a[i - 1][j - 1] : 0);
        return a;
    }
};
// [endregion]

// [region mod-positive]
// C++ keeps the sign of the dividend: -7 % 3 is -1. Add m and take the remainder again to land in 0..m-1.
ll modPositive(ll x, ll m) { return ((x % m) + m) % m; }
// [endregion]

// [region xor-prefix]
// Prefix XOR: P[i] is the XOR of the first i values, and a range XOR is two lookups, because x ^ x = 0.
struct PrefixXor {
    vector<ll> p;
    explicit PrefixXor(const vector<ll>& a) : p(a.size() + 1, 0) {
        for (size_t i = 0; i < a.size(); ++i) p[i + 1] = p[i] ^ a[i];
    }
    ll query(int l, int r) const { return p[r + 1] ^ p[l]; }               // 0-based inclusive
};
// [endregion]

// [region safe-hash]
// An unordered_map whose hash mixes the bits, so that crafted keys cannot all land in one bucket.
struct SafeHash {
    size_t operator()(unsigned long long x) const {
        static const unsigned long long salt = chrono::steady_clock::now().time_since_epoch().count();
        x += salt + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
};
using FastMap = unordered_map<ll, int, SafeHash>;
// [endregion]

// [region pairs]
// A group of c equal prefix values contains c * (c - 1) / 2 pairs, and every pair is one stretch.
ll pairsInGroups(vector<ll> prefixValues) {
    sort(prefixValues.begin(), prefixValues.end());
    ll total = 0;
    for (size_t i = 0, j; i < prefixValues.size(); i = j) {
        j = i;
        while (j < prefixValues.size() && prefixValues[j] == prefixValues[i]) ++j;
        ll c = (ll)(j - i);
        total += c * (c - 1) / 2;
    }
    return total;
}
// [endregion]

int main() {
    mt19937_64 rng(1357);

    // prefix2d against a plain loop
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 6, m = 1 + rng() % 6;
        vector<vector<ll>> g(n, vector<ll>(m));
        for (auto& row : g) for (auto& x : row) x = (ll)(rng() % 41) - 20;
        Prefix2D p(g);
        for (int r1 = 0; r1 < n; ++r1) for (int r2 = r1; r2 < n; ++r2)
            for (int c1 = 0; c1 < m; ++c1) for (int c2 = c1; c2 < m; ++c2) {
                ll want = 0;
                for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) want += g[i][j];
                assert(p.sum(r1, c1, r2, c2) == want);
            }
        auto marks = marksAbove(g, 3);
        Prefix2D pm(marks);
        ll want = 0;
        for (auto& row : g) for (ll x : row) want += x > 3;
        assert(pm.sum(0, 0, n - 1, m - 1) == want);
    }

    // diff1d
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 12;
        vector<array<ll, 3>> adds;
        vector<ll> want(n, 0);
        for (int k = rng() % 8; k > 0; --k) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            ll v = (ll)(rng() % 11) - 5;
            adds.push_back({l, r, v});
            for (int i = l; i <= r; ++i) want[i] += v;
        }
        assert(applyRangeAdds(n, adds) == want);
    }

    // diff2d
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 7, m = 1 + rng() % 7;
        Diff2D d(n, m);
        vector<vector<ll>> want(n, vector<ll>(m, 0));
        for (int k = rng() % 7; k > 0; --k) {
            int r1 = rng() % n, r2 = rng() % n, c1 = rng() % m, c2 = rng() % m;
            if (r1 > r2) swap(r1, r2);
            if (c1 > c2) swap(c1, c2);
            ll v = (ll)(rng() % 7) - 3;
            d.add(r1, c1, r2, c2, v);
            for (int i = r1; i <= r2; ++i) for (int j = c1; j <= c2; ++j) want[i][j] += v;
        }
        assert(d.finish() == want);
    }

    // modPositive and the pigeonhole fact: n >= m numbers always hide a stretch whose sum is a multiple of m
    assert(-7 % 3 == -1);
    assert(modPositive(-7, 3) == 2 && modPositive(7, 3) == 1 && modPositive(-6, 3) == 0);
    for (int t = 0; t < 2000; ++t) {
        int m = 1 + rng() % 8, n = m + rng() % 4;
        vector<ll> a(n);
        for (ll& x : a) x = (ll)(rng() % 41) - 20;
        bool found = false;
        for (int l = 0; l < n && !found; ++l) { ll s = 0; for (int r = l; r < n; ++r) { s += a[r]; if (modPositive(s, m) == 0) found = true; } }
        assert(found);
    }

    // prefix xor
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 12;
        vector<ll> a(n);
        for (ll& x : a) x = (ll)(rng() % 64);
        PrefixXor p(a);
        for (int l = 0; l < n; ++l) {
            ll x = 0;
            for (int r = l; r < n; ++r) { x ^= a[r]; assert(p.query(l, r) == x); }
        }
    }
    {   // the textbook shape of the identity: the xor of the whole row is the xor of the left part and the right part
        vector<ll> a = {5, 3, 6, 1, 7};
        PrefixXor p(a);
        assert(p.query(0, 4) == (p.query(0, 1) ^ p.query(2, 4)));
        assert(p.query(1, 3) == (3 ^ 6 ^ 1));
    }

    // safe hash map and pairs
    for (int t = 0; t < 200; ++t) {
        int n = 1 + rng() % 40;
        vector<ll> v(n);
        for (ll& x : v) x = (ll)(rng() % 6) - 3;
        FastMap cnt;
        ll viaMap = 0;
        for (ll x : v) { viaMap += cnt[x]; ++cnt[x]; }
        assert(viaMap == pairsInGroups(v));
    }
    cout << "snippets ok\n";
}
