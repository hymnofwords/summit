#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 16);
    cout << n << "\n";
    for (int t = 0; t < 2; ++t) {
        for (int i = 0; i < n; ++i) cout << R(-4, 4) << " ";
        cout << "\n";
    }
}
