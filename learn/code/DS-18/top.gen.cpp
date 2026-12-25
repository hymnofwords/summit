#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](int lo, int hi) { return lo + int(rng() % uint64_t(hi - lo + 1)); };
    int n = pick(1, 60), q = pick(1, 30), shape = pick(0, 2);
    cout << n << ' ' << q << '\n';
    for (int v = 1; v < n; v++) cout << (shape == 0 ? v - 1 : shape == 1 ? 0 : pick(0, v - 1)) << ' ';
    cout << '\n';
    for (int v = 0; v < n; v++) cout << pick(-20, 20) << ' ';
    cout << '\n';
    while (q--) cout << pick(0, n - 1) << ' ' << pick(-20, 20) << '\n';
}
