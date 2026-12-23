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
// largest distance between a raw coefficient and its rounding, a health check for FFT
double worstError(const vector<ll>& a, const vector<ll>& b) {
    int size = a.size() + b.size() - 1, n = 1;
    while (n < size) n *= 2;
    vector<cd> x(a.begin(), a.end()), y(b.begin(), b.end());
    x.resize(n), y.resize(n);
    fft(x, false), fft(y, false);
    for (int i = 0; i < n; ++i) x[i] *= y[i];
    fft(x, true);
    double worst = 0;
    for (int i = 0; i < size; ++i) worst = max(worst, abs(x[i].real() - llround(x[i].real())));
    return worst;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    auto c = multiply(a, b);
    if (worstError(a, b) > 0.25) c.assign(c.size(), -1);       // not trustworthy
    for (ll x : c) cout << x << " ";
    cout << "\n";
}
