#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// real roots of a x^2 + b x + c = 0 (a != 0), in increasing order, without cancellation
vector<double> quadratic(ll a, ll b, ll c) {
    __int128 d = (__int128)b * b - (__int128)4 * a * c;          // exact: the sign decides how many roots
    if (d < 0) return {};
    if (d == 0) return {-(double)b / (2.0 * (double)a) + 0.0};
    double s = sqrt((double)d);
    double q = -0.5 * ((double)b + (b >= 0 ? s : -s));           // b and the root are added with equal signs
    double r1 = q / (double)a + 0.0, r2 = (double)c / q + 0.0;    // second root from the product c / a
    if (r1 > r2) swap(r1, r2);
    return {r1, r2};
}
// [endregion]
int main() {
    ll a, b, c;
    cin >> a >> b >> c;
    auto r = quadratic(a, b, c);
    cout << r.size() << "\n" << setprecision(12);
    for (auto x : r) cout << x << "\n";
}
