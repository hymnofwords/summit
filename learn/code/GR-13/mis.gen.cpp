#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int a = R(1, 5), b = R(1, 5), m = R(0, 12);
    cout << a << " " << b << " " << m << "\n";
    while (m--) cout << R(0, a - 1) << " " << R(0, b - 1) << "\n";
}
