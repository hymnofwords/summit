#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<vector<ll>> v(4, vector<ll>(n));
    for (auto& row : v) for (ll& x : row) scanf("%lld", &x);
    ll total = 0;
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) for (int k = 0; k < n; ++k) for (int l = 0; l < n; ++l)
        total += v[0][i] + v[1][j] + v[2][k] + v[3][l] == 0;
    printf("%lld\n", total);
}
