#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    int n, s;
    cin >> n >> s;
    // [region snippet]
    auto count = [&](int faces) {                      // {sequences with sum >= s, all sequences}
        vector<long long> w(6 * n + 1, 0);
        w[0] = 1;
        for (int d = 0; d < n; ++d)
            for (int x = 6 * n; x >= 0; --x) {
                long long v = 0;
                for (int f = 1; f <= faces && f <= x; ++f) v += w[x - f];
                w[x] = v;
            }
        pair<long long, long long> res{0, 0};
        for (int x = 0; x <= 6 * n; ++x) res.second += w[x], res.first += x >= s ? w[x] : 0;
        return res;
    };
    auto six = count(6), five = count(5);              // "has a six" = all minus "faces 1..5 only"
    // [endregion]
    cout << fraction(six.first - five.first, six.second - five.second) << "\n";
}
