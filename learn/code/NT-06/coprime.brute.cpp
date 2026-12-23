#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    ll c = 0, s = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) c += gcd(i, j) == 1, s += gcd(i, j);
    cout << c << " " << s << "\n";
}
