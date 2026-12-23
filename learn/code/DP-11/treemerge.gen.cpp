#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10);
    cout << n << " " << R(1, n) << "\n";
    for (int i = 0; i < n; ++i) cout << R(-9, 9) << " ";
    cout << "\n";
    for (int i = 1; i < n; ++i) cout << R(0, i - 1) << " ";
    cout << "\n";
}
