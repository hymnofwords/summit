#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 5), m = R(0, 9);
    cout << n << " " << m << " " << R(0, 40) << "\n";
    while (m--) cout << R(0, n - 1) << " " << R(0, n - 1) << "\n";
}
