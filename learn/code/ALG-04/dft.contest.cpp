#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
// [region snippet]
// multiply through values: evaluate at roots of unity, multiply pointwise, interpolate
vector<cd> dft(const vector<cd>& a, int sign) {
    int n = a.size();
    vector<cd> r(n);
    for (int k = 0; k < n; ++k)
        for (int j = 0; j < n; ++j) r[k] += a[j] * polar(1.0, sign * 2 * numbers::pi * k * j / n);
    return r;
}
vector<ll> multiply(const vector<ll>& a, const vector<ll>& b) {
    int size = a.size() + b.size() - 1;
    vector<cd> x(a.begin(), a.end()), y(b.begin(), b.end());
    x.resize(size), y.resize(size);
    auto fx = dft(x, 1), fy = dft(y, 1);
    for (int i = 0; i < size; ++i) fx[i] *= fy[i];
    auto z = dft(fx, -1);
    vector<ll> c(size);
    for (int i = 0; i < size; ++i) c[i] = llround(z[i].real() / size);      // inverse needs 1/n
    return c;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    auto c = multiply(a, b);
    for (ll x : c) cout << x << " ";
    cout << "\n";
}
