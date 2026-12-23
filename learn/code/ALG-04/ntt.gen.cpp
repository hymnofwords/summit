#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 40), m = R(1, 40);
    cout << n << " " << m << "\n";
    for (int i = 0; i < n + m; ++i) cout << R(0, 998244352) << " ";
    cout << "\n";
}
