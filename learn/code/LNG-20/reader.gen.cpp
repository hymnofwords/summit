#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(0, 40);
    for (int i = 0; i < n; ++i) cout << R(-1000000, 1000000) << (R(0, 4) ? " " : "\n");
    cout << "\n";
}
