#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int r = R(1, 5), n = R(1, 12), k = R(1, 6);
    cout << r << " " << n << "\n";
    while (n--) cout << R(-k, k) << " " << R(-k, k) << "\n";
}
