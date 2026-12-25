#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](int lo, int hi) { return lo + int(rng() % uint64_t(hi - lo + 1)); };
    const int choice[] = {1, 4, 6, 7, 9, 13, 17};
    int bits = choice[pick(0, 6)], q = pick(1, 200), top = (1 << bits) - 1;
    vector<int> pool(pick(1, 40));
    for (int& x : pool) x = pick(0, top);
    cout << bits << ' ' << q << '\n';
    while (q--) {
        int x = pick(0, 4) ? pool[pick(0, int(pool.size()) - 1)] : pick(0, top);
        cout << "++-?>>"[pick(0, 5)] << ' ' << x << '\n';
    }
}
