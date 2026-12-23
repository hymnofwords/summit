#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10), k = R(1, n), hi = R(0, 2) == 0 ? 2 : 20;
    cout << n << " " << k << "\n";
    while (n--) cout << R(0, hi) << " ";
    cout << "\n";
}
