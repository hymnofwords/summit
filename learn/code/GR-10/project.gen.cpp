#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), m = R(0, 10);
    cout << n << " " << m << "\n";
    for (int i = 0; i < n; ++i) cout << R(-20, 20) << " ";
    cout << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, n) << " " << R(1, n) << "\n";
}
