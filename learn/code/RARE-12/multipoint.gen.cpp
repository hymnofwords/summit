#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    const int P = 998244353;
    auto V = [&] { return R(0, 3) == 0 ? R(0, 3) : R(0, P - 1); };
    int n = R(0, 3) ? R(1, 120) : R(1, 6), m = R(0, 3) ? R(1, 120) : R(1, 18);
    cout << n << " " << m << "\n";
    for (int i = 0; i < n; ++i) cout << V() << " ";
    cout << "\n";
    for (int i = 0; i < m; ++i) cout << V() << " ";
    cout << "\n";
}
