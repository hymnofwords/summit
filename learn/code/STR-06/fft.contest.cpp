#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// all positions where the pattern (with '?' wildcards) matches, using one number theoretic transform
const u64 P = 998244353;
u64 power(u64 a, u64 e) {
    u64 r = 1;
    for (; e; e >>= 1, a = a * a % P)
        if (e & 1) r = r * a % P;
    return r;
}
void ntt(vector<u64>& a, bool inverse) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        u64 w = power(3, (P - 1) / len);
        if (inverse) w = power(w, P - 2);
        for (int i = 0; i < n; i += len) {
            u64 x = 1;
            for (int j = 0; j < len / 2; ++j, x = x * w % P) {
                u64 u = a[i + j], v = a[i + j + len / 2] * x % P;
                a[i + j] = (u + v) % P;
                a[i + j + len / 2] = (u + P - v) % P;
            }
        }
    }
    if (inverse) {
        u64 scale = power(n, P - 2);
        for (u64& x : a) x = x * scale % P;
    }
}
vector<int> wildcardMatch(const string& text, const string& pat) {
    int n = text.size(), m = pat.size(), size = 1;
    if (m > n) return {};
    while (size < n + m) size *= 2;
    auto code = [](char c) -> u64 { return c == '?' ? 0 : c - 'a' + 1; };
    vector<u64> total(size, 0);
    for (int term = 0; term < 3; ++term) {              // sum of p t (p - t)^2 = p^3 t - 2 p^2 t^2 + p t^3
        vector<u64> a(size, 0), b(size, 0);
        for (int i = 0; i < n; ++i) a[i] = power(code(text[i]), 1 + term);
        for (int j = 0; j < m; ++j) b[m - 1 - j] = power(code(pat[j]), 3 - term);
        ntt(a, false), ntt(b, false);
        u64 coef = term == 1 ? P - 2 : 1;
        for (int i = 0; i < size; ++i) total[i] = (total[i] + coef * a[i] % P * b[i]) % P;
    }
    ntt(total, true);
    vector<int> out;
    for (int s = 0; s + m <= n; ++s)
        if (total[s + m - 1] == 0) out.push_back(s);     // zero means every pair agrees or has a wildcard
    return out;
}
// [endregion]
int main() {
    string t, p;
    cin >> t >> p;
    auto v = wildcardMatch(t, p);
    cout << v.size() << "\n";
    for (int x : v) cout << x << " ";
    cout << "\n";
}
