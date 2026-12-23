#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), m = n > 1 ? R(0, 10) : 0;
    cout << n << " " << m << "\n";
    while (m--) {
        int u = R(0, n - 2), v = R(u + 1, n - 1);
        cout << u << " " << v << "\n";
    }
}
