#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 40), q = R(1, 25), top = R(1, 10);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(1, top) << " ";
    cout << "\n";
    for (int i = 0; i < q; ++i) { int l = R(1, n), r = R(1, n); cout << min(l, r) << " " << max(l, r) << "\n"; }
}
