#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937 rng(argc > 1 ? (unsigned)stoul(argv[1]) : 42u);
    auto R = [&](int a, int b) { return uniform_int_distribution<int>(a, b)(rng); };
    int r = R(1, 6), c = R(1, 6), k = R(0, r * c), q = R(1, 8);
    cout << r << " " << c << " " << k << " " << q << "\n";
    vector<int> ids(r * c);
    iota(ids.begin(), ids.end(), 0);
    shuffle(ids.begin(), ids.end(), rng);
    for (int i = 0; i < k; ++i) cout << ids[i] / c << " " << ids[i] % c << " " << R(0, 99) << "\n";
    while (q--) cout << R(0, r - 1) << " " << R(0, c - 1) << "\n";
}
