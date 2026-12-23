#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 9), m = R(1, 18);
    cout << n << " " << m << "\n";
    while (m--) {
        int a = R(0, n - 1), b = R(0, n - 2);
        if (b >= a) ++b;
        cout << a << " " << b << " " << R(-10, 20) << "\n";
    }
    for (int i = 0; i < n; ++i) cout << R(0, 1) << " ";
    cout << "\n";
}
