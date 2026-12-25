#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](int lo, int hi) { return lo + int(rng() % uint64_t(hi - lo + 1)); };
    int q = pick(1, 120), deep = pick(0, 1);
    vector<int> length{0};
    cout << q << '\n';
    while (q--) {
        int v = deep && pick(0, 9) ? int(length.size()) - 1 : pick(0, int(length.size()) - 1);
        if (pick(0, 2) == 0 && length[v]) cout << "g " << v << ' ' << pick(0, length[v] - 1) << '\n';
        else {
            cout << (pick(0, 1) ? 'f' : 'b') << ' ' << v << ' ' << pick(0, 999) << '\n';
            length.push_back(length[v] + 1);
        }
    }
}
