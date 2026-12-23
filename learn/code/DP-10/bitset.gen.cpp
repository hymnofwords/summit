#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10), hi = R(0, 3) == 0 ? 60000 : 12;
    cout << n << " " << R(0, hi * 3 > 100000 ? 100000 : hi * 3) << "\n";
    while (n--) cout << R(1, hi) << " ";
    cout << "\n";
}
