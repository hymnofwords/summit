#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6);
    cout << 2 << " " << n << "\n";
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < n; ++j) cout << R(-9, 9) << " ";
        cout << "\n";
    }
}
