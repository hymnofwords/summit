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
// two real sequences with one forward transform: pack them as real and imaginary parts
vector<ll> multiplyPacked(const vector<ll>& a, const vector<ll>& b) {
    int size = a.size() + b.size() - 1, n = 1;
    while (n < size) n *= 2;
    vector<cd> x(n);
    for (size_t i = 0; i < a.size(); ++i) x[i].real(a[i]);
    for (size_t i = 0; i < b.size(); ++i) x[i].imag(b[i]);
    fft(x, false);
    for (cd& v : x) v *= v;                      // (A + iB)^2 = A^2 - B^2 + 2iAB
    fft(x, true);
    vector<ll> c(size);
    for (int i = 0; i < size; ++i) c[i] = llround(x[i].imag() / 2);
    return c;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    auto c = multiplyPacked(a, b);
    for (ll x : c) cout << x << " ";
    cout << "\n";
}
