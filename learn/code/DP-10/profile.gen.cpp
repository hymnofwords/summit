#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int h = R(1, 4), w = R(1, 5), p = R(0, 3);
    cout << h << " " << w << "\n";
    while (h--) { for (int i = 0; i < w; ++i) cout << (R(0, 9) < p ? '#' : '.'); cout << "\n"; }
}
