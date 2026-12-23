#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 30), k = R(0, 10);
    cout << n << " " << k << "\n";
    for (int i = 1; i < n; ++i) cout << R(R(0, 1) ? 0 : i - 1, i - 1) << " " << i << "\n";
}
