#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937 rng(argc > 1 ? (unsigned)stoul(argv[1]) : 42u);
    auto R = [&](int a, int b) { return uniform_int_distribution<int>(a, b)(rng); };
    int big = R(0, 3) == 0, r = R(1, big ? 30 : 6), c = R(1, big ? 30 : 6), den = R(3, 12);
    cout << r << " " << c << "\n";
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) cout << (R(1, den) == 1 ? '#' : '.');
        cout << "\n";
    }
}
