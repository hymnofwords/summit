#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using ll = long long;
// turn point p by k quarter turns counter-clockwise around c, using complex multiplication
complex<ll> turn(complex<ll> p, complex<ll> c, int k) {
    const complex<ll> quarter[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    complex<ll> v = p - c, u = quarter[((k % 4) + 4) % 4];
    return c + complex<ll>(v.real() * u.real() - v.imag() * u.imag(),
                           v.real() * u.imag() + v.imag() * u.real());
}
// [endregion]
int main() {
    ll px, py, cx, cy;
    int k;
    cin >> px >> py >> cx >> cy >> k;
    auto r = turn({px, py}, {cx, cy}, k);
    cout << r.real() << " " << r.imag() << "\n";
}
