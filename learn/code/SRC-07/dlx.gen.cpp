#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](int lo, int hi) { return lo + int(rng() % uint64_t(hi - lo + 1)); };
    int n = pick(1, 8), m = pick(0, 12);
    cout << n << ' ' << m << '\n';
    while (m--) {
        vector<int> cols(n);
        iota(cols.begin(), cols.end(), 1);
        shuffle(cols.begin(), cols.end(), rng);
        int k = pick(1, min(n, 4));
        cout << k;
        for (int i = 0; i < k; i++) cout << ' ' << cols[i];
        cout << '\n';
    }
}
