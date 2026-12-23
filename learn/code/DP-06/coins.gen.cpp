#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 12);
    cout << n << " " << R(0, n) << "\n";
    for (int i = 0; i < n; ++i) printf("%.2f ", R(0, 100) / 100.0);
    cout << "\n";
}
