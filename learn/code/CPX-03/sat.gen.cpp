#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), m = R(0, 25);
    cout << n << " " << m << "\n";
    for (int i = 0; i < m; ++i) {
        int k = R(1, 3);
        cout << k;
        for (int j = 0; j < k; ++j) cout << " " << (R(0, 1) ? 1 : -1) * R(1, n);
        cout << "\n";
    }
}
