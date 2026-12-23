#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 5), m = R(0, 10);
    cout << n << " " << m << " " << R(1, n) << " " << R(1, n) << " " << R(0, 20) << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, n) << " " << R(1, n) << " " << R(1, 20) << "\n";
}
