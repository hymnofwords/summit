#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 5), m = R(1, 5), k = R(1, 5);
    cout << n << " " << m << " " << k << "\n";
    for (int i = 0; i < n * m + m * k; ++i) cout << (R(0, 3) ? R(0, 9) : 1000000000 + R(0, 6)) << " ";
    cout << "\n";
}
