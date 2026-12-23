#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10), q = R(1, 10);
    cout << n << " " << q << "\n";
    int span = R(0, 1) ? 3 : 1000000000;
    for (int i = 0; i < n; ++i) cout << R(-span, span) << " ";
    cout << "\n";
    while (q--) { int l = R(1, n), r = R(1, n); if (l > r) swap(l, r); cout << l << " " << r << " " << R(1, r - l + 1) << "\n"; }
}
