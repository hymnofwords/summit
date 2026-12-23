#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 20), m = R(1, 20), mod = R(0, 1) ? 1000000007 : R(2, 1000000007);
    cout << n << " " << m << " " << mod << "\n";
    for (int i = 0; i < n + m; ++i) cout << R(0, mod - 1) << " ";
    cout << "\n";
}
