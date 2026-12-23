#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<array<ll, 4>> r(n);
    for (auto& [a, b, c, d] : r) cin >> a >> b >> c >> d;
    vector<ll> xs, ys;
    for (auto& a : r) xs.push_back(a[0]), xs.push_back(a[2]), ys.push_back(a[1]), ys.push_back(a[3]);
    sort(xs.begin(), xs.end());
    sort(ys.begin(), ys.end());
    ll area = 0;
    for (size_t i = 0; i + 1 < xs.size(); ++i)
        for (size_t j = 0; j + 1 < ys.size(); ++j)
            for (auto& a : r)
                if (a[0] <= xs[i] && xs[i + 1] <= a[2] && a[1] <= ys[j] && ys[j + 1] <= a[3]) {
                    area += (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
                    break;
                }
    cout << area << "\n";
}
