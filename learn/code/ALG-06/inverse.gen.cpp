#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 3), p = R(0, 1) ? 2 : 3;
    cout << n << " " << p << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) cout << R(0, p - 1) << " ";
        cout << "\n";
    }
}
