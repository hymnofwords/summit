#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), q = R(1, 6);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(1, 20) << " ";
    cout << "\n";
    while (q--) cout << R(0, 60) << "\n";
}
