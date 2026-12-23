#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 12), k = R(0, 3) == 0 ? (1 << 20) - 1 : 15;
    cout << n << "\n";
    while (n--) cout << R(0, k) << " ";
    cout << "\n";
}
