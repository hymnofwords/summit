#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 3), m = R(1, 4);
    cout << n << " " << m + 1 << "\n";
    for (int j = 0; j < n; ++j) cout << R(-3, 9) << " ";
    cout << "\n";
    for (int j = 0; j < n; ++j) cout << 1 << " ";
    cout << R(1, 10) << "\n";
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) cout << R(-4, 6) << " ";
        cout << R(-8, 12) << "\n";
    }
}
