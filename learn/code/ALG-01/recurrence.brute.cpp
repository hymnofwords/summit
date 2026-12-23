#include <bits/stdc++.h>
using namespace std;
int main() {
    int d, n;
    cin >> d >> n;
    vector<long long> c(d), f(d);
    for (auto& x : c) cin >> x;
    for (auto& x : f) cin >> x;
    for (int i = d; i <= n; ++i) {
        long long s = 0;
        for (int j = 0; j < d; ++j) s = (s + c[j] * f[i - 1 - j]) % 1000000007;
        f.push_back(s);
    }
    cout << f[n] % 1000000007 << "\n";
}
