#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
// [region snippet]
void fft(vector<cd>& a, bool invert) {                 // size must be a power of two
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i) {                  // bit-reversal permutation
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    static vector<cd> root{cd(0), cd(1)};                 // root[len + k] = e^{i pi k / len}
    while ((int)root.size() < n) {
        int half = root.size();
        root.resize(2 * half);
        for (int k = half; k < 2 * half; ++k) root[k] = polar(1.0, numbers::pi * (k - half) / half);
    }
    for (int len = 1; len < n; len *= 2)
        for (int i = 0; i < n; i += 2 * len)
            for (int k = 0; k < len; ++k) {
                cd w = invert ? conj(root[len + k]) : root[len + k];
                cd u = a[i + k], v = a[i + k + len] * w;
                a[i + k] = u + v, a[i + k + len] = u - v;  // butterfly
            }
    if (invert)
        for (cd& x : a) x /= n;
}
vector<ll> multiply(const vector<ll>& a, const vector<ll>& b) {
    int size = a.size() + b.size() - 1, n = 1;
    while (n < size) n *= 2;
    vector<cd> x(a.begin(), a.end()), y(b.begin(), b.end());
    x.resize(n), y.resize(n);
    fft(x, false), fft(y, false);
    for (int i = 0; i < n; ++i) x[i] *= y[i];
    fft(x, true);
    vector<ll> c(size);
    for (int i = 0; i < size; ++i) c[i] = llround(x[i].real());
    return c;
}
// positions where pattern matches text; '?' in either matches anything
vector<int> wildcardMatch(const string& text, const string& pat) {
    int n = text.size(), m = pat.size();
    auto value = [](char c) { return c == '?' ? 0LL : (ll)(c - 'a' + 1); };
    vector<ll> total(n + m - 1, 0);
    for (int term = 0; term < 3; ++term) {            // sum p t (p - t)^2 = p^3 t - 2 p^2 t^2 + p t^3
        vector<ll> a(m), b(n);
        for (int i = 0; i < m; ++i) {
            ll v = value(pat[m - 1 - i]);
            a[i] = term == 0 ? v * v * v : term == 1 ? v * v : v;
        }
        for (int j = 0; j < n; ++j) {
            ll v = value(text[j]);
            b[j] = term == 0 ? v : term == 1 ? v * v : v * v * v;
        }
        auto c = multiply(a, b);
        for (size_t k = 0; k < c.size(); ++k) total[k] += (term == 1 ? -2 : 1) * c[k];
    }
    vector<int> out;
    for (int s = 0; s + m <= n; ++s)
        if (total[s + m - 1] == 0) out.push_back(s);
    return out;
}
// [endregion]
int main() {
    string t, p;
    cin >> t >> p;
    auto r = wildcardMatch(t, p);
    cout << r.size() << "\n";
    for (int x : r) cout << x << " ";
    cout << "\n";
}
