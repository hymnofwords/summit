#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 12);
    cout << n << "\n";
    for (int v = 1; v < n; ++v) cout << R(1, v) << " ";
    cout << "\n";
    for (int v = 0; v < n; ++v) cout << R(-9, 9) << " " << R(-40, 40) << " " << R(-10, 10) << "\n";
}
