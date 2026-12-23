#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(0, 8), m = R(0, 8), k = R(1, 6);
    cout << n << " " << m << "\n";
    for (int i = 0; i < n + m; ++i) {
        int c = R(-k, k), a = R(-k, k), b = R(-k, k);
        cout << c << " " << min(a, b) << " " << max(a, b) << "\n";
    }
}
