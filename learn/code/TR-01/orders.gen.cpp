#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000057 + 51);
    int n = 1 + rng() % 9, mode = rng() % 3;
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin() + 1, label.end(), rng);
    vector<int> L(n + 1, 0), R(n + 1, 0);
    vector<pair<int, int>> freeSlots = {{label[0], 0}, {label[0], 1}};
    for (int i = 1; i < n; ++i) {
        size_t k = mode == 0 ? freeSlots.size() - 1 : mode == 1 ? 0 : rng() % freeSlots.size();
        auto [p, side] = freeSlots[k];
        freeSlots.erase(freeSlots.begin() + k);
        (side ? R : L)[p] = label[i];
        freeSlots.push_back({label[i], 0});
        freeSlots.push_back({label[i], 1});
    }
    printf("%d\n", n);
    for (int i = 1; i <= n; ++i) printf("%d %d\n", L[i], R[i]);
}
