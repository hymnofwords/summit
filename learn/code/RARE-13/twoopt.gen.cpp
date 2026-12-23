#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(4, 12), q = R(1, 12), w = R(1, 100);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(0, w) << " " << R(0, w) << "\n";
    while (q--) {
        int i = R(1, n - 1), j = R(1, n - 1);
        cout << min(i, j) << " " << max(i, j) << "\n";
    }
}
