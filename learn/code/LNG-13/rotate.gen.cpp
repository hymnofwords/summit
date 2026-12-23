#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937 rng(argc > 1 ? (unsigned)stoul(argv[1]) : 42u);
    auto R = [&](int a, int b) { return uniform_int_distribution<int>(a, b)(rng); };
    int n = R(3, 9), q = R(1, 8);
    cout << n << " " << q << "\n";
    for (int i = 0; i < n; ++i) cout << R(-99, 99) << " \n"[i + 1 == n];
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    while (q--) { shuffle(p.begin(), p.end(), rng); cout << p[0] << " " << p[1] << " " << p[2] << "\n"; }
}
