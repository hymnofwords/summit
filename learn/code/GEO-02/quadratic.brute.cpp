#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll a, b, c;
    cin >> a >> b >> c;
    vector<long double> r;
    long double A = a, B = b, C = c;
    if (A < 0) A = -A, B = -B, C = -C;
    auto f = [&](long double x) { return (A * x + B) * x + C; };
    ll d = b * b - 4 * a * c;
    long double vertex = -B / (2 * A);
    if (d == 0) r.push_back(vertex);
    if (d > 0)
        for (long double far : {-2e9L, 2e9L}) {                     // one sign change on each side of the vertex
            long double lo = vertex, hi = far;                      // f(lo) < 0 < f(hi)
            for (int i = 0; i < 200; ++i) {
                long double mid = (lo + hi) / 2;
                (f(mid) < 0 ? lo : hi) = mid;
            }
            r.push_back(lo);
        }
    cout << r.size() << "\n" << setprecision(12);
    for (auto x : r) cout << x << "\n";
}
