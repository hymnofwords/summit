#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// compare two substrings: binary search the common length with hashes, then look at one letter
struct Hasher {
    static constexpr u64 MOD = (1ULL << 61) - 1;
    static u64 mul(u64 a, u64 b) {
        __uint128_t x = (__uint128_t)a * b;
        u64 r = (u64)(x >> 61) + (u64)(x & MOD);
        return r >= MOD ? r - MOD : r;
    }
    string s;
    vector<u64> h, pw;
    Hasher(const string& str, u64 base) : s(str), h(str.size() + 1, 0), pw(str.size() + 1, 1) {
        for (int i = 0; i < (int)s.size(); ++i) {
            h[i + 1] = (mul(h[i], base) + s[i]) % MOD;
            pw[i + 1] = mul(pw[i], base);
        }
    }
    u64 get(int l, int len) const { return (h[l + len] + MOD - mul(h[l], pw[len])) % MOD; }
    int compare(int a, int la, int b, int lb) const {           // -1, 0 or 1 in dictionary order
        int lo = 0, hi = min(la, lb);
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (get(a, mid) == get(b, mid)) lo = mid;
            else hi = mid - 1;
        }
        if (lo == min(la, lb)) return la < lb ? -1 : la > lb;
        return s[a + lo] < s[b + lo] ? -1 : 1;
    }
};
// [endregion]
int main() {
    string s;
    int q;
    cin >> s >> q;
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    Hasher h(s, rng() % (Hasher::MOD - 1000) + 500);
    while (q--) {
        int a, la, b, lb;
        cin >> a >> la >> b >> lb;
        cout << h.compare(a, la, b, lb) << "\n";
    }
}
