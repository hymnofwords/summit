#include <bits/stdc++.h>
using namespace std;
using ll = long long;
void row(int i, long long term, long long gap, const char* action, const vector<long long>& c, int len) {
    const long long p = 1000000007;
    auto show = [&](long long x) { return to_string(x > p / 2 ? x - p : x); };
    string rule;
    for (int j = 1; j <= len; ++j) rule += (j > 1 ? ", " : "") + show((p - c[j]) % p);
    printf("| %d | %s | %s | %s | %d | %s |\n", i, show(term).c_str(), show(gap).c_str(), action, len, len ? rule.c_str() : "(none)");
}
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
        if (gap == 0) { row(i, s[i], gap, "keep", c, len); ++shift; continue; }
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
        row(i, s[i], gap, shift == 1 ? "fix, grow" : "fix", c, len);
    }
    vector<ll> rec(len);
    for (int j = 0; j < len; ++j) rec[j] = (MOD - c[j + 1]) % MOD;
    return rec;
}
int main() {
    puts("| i | term | gap | action | length | rule after this term |");
    puts("|:---:|:---:|:---:|:---:|:---:|:---:|");
    berlekampMassey({1, 1, 2, 3, 5, 8});
}
