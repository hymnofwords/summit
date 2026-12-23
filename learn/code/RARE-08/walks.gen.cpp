#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6), m = R(0, 12);
    ll k = R(0, 1) ? R(0, 12) : 1000000000LL * R(1, 1000) + R(0, 999);
    cout << n << " " << m << " " << k << "\n";
    while (m--) cout << R(0, n - 1) << " " << R(0, n - 1) << "\n";
}
