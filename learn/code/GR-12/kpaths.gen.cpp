#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6), m = n > 1 ? R(0, 12) : 0;
    cout << n << " " << m << " " << R(1, 5) << "\n";
    while (m--) {
        int u = R(0, n - 1), v = (u + R(1, n - 1)) % n;
        cout << u << " " << v << " " << R(1, 4) << "\n";
    }
}
