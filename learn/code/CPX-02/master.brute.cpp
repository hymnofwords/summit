#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b, n; int d;
    cin >> a >> b >> d >> n;
    vector<long long> t(n + 1);
    for (long long m = 0; m <= n; ++m) {
        long long own = 1;
        for (int i = 0; i < d; ++i) own *= m;
        t[m] = m < b ? own : a * t[m / b] + own;
    }
    cout << t[n] << "\n";
}
