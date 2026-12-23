#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(0, 3) == 0 ? 100000 : 3;
    for (int i = 0; i < 4; ++i) cout << R(-k, k) << " " << R(-k, k) << " " << R(-k, k) << "\n";
}
