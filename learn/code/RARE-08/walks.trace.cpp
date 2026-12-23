#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
// shortest recurrence s[i] = rec[0] * s[i-1] + rec[1] * s[i-2] + ... for the whole input
vector<ll> berlekampMassey(const vector<ll>& s) {
    vector<ll> c{1}, b{1};                 // current rule and the rule before the last length change
    int len = 0, shift = 1;
    ll oldGap = 1;
    for (int i = 0; i < (int)s.size(); ++i) {
        ll gap = s[i];                     // how far the current rule misses term i
        for (int j = 1; j <= len; ++j) gap = (gap + c[j] * s[i - j]) % MOD;
        if (gap == 0) { ++shift; continue; }
        vector<ll> keep = c;
        ll scale = gap * power(oldGap, MOD - 2) % MOD;
        c.resize(max(c.size(), b.size() + shift), 0);
        for (size_t j = 0; j < b.size(); ++j)
            c[j + shift] = (c[j + shift] + (MOD - scale) * b[j]) % MOD;
        if (2 * len <= i) {                // the rule has to become longer
            len = i + 1 - len;
            b = keep, oldGap = gap, shift = 1;
        } else {
            ++shift;
        }
        c.resize(max(c.size(), (size_t)len + 1), 0);
    }
    vector<ll> rec(len);
    for (int j = 0; j < len; ++j) rec[j] = (MOD - c[j + 1]) % MOD;
    return rec;
}
// term number k (from 0) of the sequence that starts with s and follows rec
ll kthTerm(const vector<ll>& s, const vector<ll>& rec, ll k) {
    int n = rec.size();
    if (n == 0) return 0;
    auto reduce = [&](vector<ll>& a) {     // rewrite powers x^n and higher using the rule
        for (int i = (int)a.size() - 1; i >= n; --i)
            for (int j = 1; j <= n; ++j) a[i - j] = (a[i - j] + a[i] * rec[j - 1]) % MOD;
        a.resize(n);
    };
    vector<ll> r(n, 0);
    r[0] = 1;                              // the polynomial 1, which is x^0
    for (int bit = 62; bit >= 0; --bit) {
        vector<ll> square(2 * n - 1, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) square[i + j] = (square[i + j] + r[i] * r[j]) % MOD;
        reduce(square);
        r = square;
        if (k >> bit & 1) {
            r.insert(r.begin(), 0);        // multiply by x
            reduce(r);
        }
    }
    ll answer = 0;
    for (int i = 0; i < n; ++i) answer = (answer + r[i] * s[i]) % MOD;
    return answer;
}
// number of walks with exactly k edges from vertex 0 to vertex n-1
ll walks(int n, const vector<pair<int, int>>& edges, ll k) {
    vector<ll> at(n, 0), terms;
    at[0] = 1;
    for (int step = 0; step < 2 * n + 2; ++step) {   // 2n terms are enough for n states
        terms.push_back(at[n - 1]);
        vector<ll> next(n, 0);
        for (auto [a, b] : edges) next[b] = (next[b] + at[a]) % MOD;
        at = next;
    }
    puts("| length | walks from 0 to 2 |\n|:---:|:---:|");
    for (size_t i = 0; i < terms.size(); ++i) printf("| %zu | %lld |\n", i, terms[i]);
    vector<ll> rec = berlekampMassey(terms);
    printf("\nRule found:");
    for (ll x : rec) printf(" %lld", x > MOD / 2 ? x - MOD : x);
    printf("\n");
    return kthTerm(terms, rec, k);
}
int main() {
    walks(3, {{0, 1}, {1, 2}, {2, 0}, {0, 0}}, 8);
}
