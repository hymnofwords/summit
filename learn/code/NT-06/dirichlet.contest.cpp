#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// h[n] = sum over divisors d of n of f[d] * g[n / d]; arrays are 1-indexed, O(n log n)
vector<ll> convolve(const vector<ll>& f, const vector<ll>& g) {
    int n = f.size() - 1;
    vector<ll> h(n + 1, 0);
    for (int d = 1; d <= n; ++d)
        for (int k = 1; d * k <= n; ++k) h[d * k] += f[d] * g[k];
    return h;
}
// the g with f * g = identity (1, 0, 0, ...), for f[1] = 1
vector<ll> inverseOf(const vector<ll>& f) {
    int n = f.size() - 1;
    vector<ll> g(n + 1, 0), pending(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        g[i] = (i == 1) - pending[i];                            // all smaller terms are already in
        for (int k = 2; i * k <= n; ++k) pending[i * k] += g[i] * f[k];
    }
    return g;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> f(n + 1), g(n + 1);
    for (int i = 1; i <= n; ++i) cin >> f[i];
    for (int i = 1; i <= n; ++i) cin >> g[i];
    auto h = convolve(f, g);
    for (int i = 1; i <= n; ++i) cout << (i > 1 ? " " : "") << h[i];
    cout << "\n";
    f[1] = 1;
    auto inv = inverseOf(f);
    for (int i = 1; i <= n; ++i) cout << (i > 1 ? " " : "") << inv[i];
    cout << "\n";
}
