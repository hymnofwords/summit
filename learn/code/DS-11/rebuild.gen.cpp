#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 30), q = R(1, 30);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(-50, 50) << " ";
    cout << "\n";
    for (int i = 0; i < q; ++i) {
        if (R(0, 1)) cout << 1 << " " << R(1, n) << " " << R(-50, 50) << "\n";
        else { int l = R(1, n), r = R(1, n); cout << 2 << " " << min(l, r) << " " << max(l, r) << "\n"; }
    }
}
