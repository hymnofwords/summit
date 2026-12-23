#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    const int P = 998244353;
    auto V = [&] { return R(0, 3) == 0 ? R(0, 3) : R(0, P - 1); };
    int m = R(1, 60), n = R(0, 5) ? m + R(0, 60) : R(1, m);
    cout << n << " " << m << "\n";
    for (int i = 0; i < n; ++i) cout << V() << " ";
    cout << "\n";
    for (int i = 0; i + 1 < m; ++i) cout << V() << " ";
    cout << R(1, P - 1) << "\n";
}
