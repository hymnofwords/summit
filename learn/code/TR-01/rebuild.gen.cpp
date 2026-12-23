#include <bits/stdc++.h>
using namespace std;
vector<int> L, R, pre, in;
void go(int v) {
    if (!v) return;
    pre.push_back(v);
    go(L[v]);
    in.push_back(v);
    go(R[v]);
}
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000059 + 52);
    int n = 1 + rng() % 9, mode = rng() % 3;
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin(), label.end(), rng);
    L.assign(n + 1, 0); R.assign(n + 1, 0);
    vector<pair<int, int>> freeSlots = {{label[0], 0}, {label[0], 1}};
    for (int i = 1; i < n; ++i) {
        size_t k = mode == 0 ? freeSlots.size() - 1 : mode == 1 ? 0 : rng() % freeSlots.size();
        auto [p, side] = freeSlots[k];
        freeSlots.erase(freeSlots.begin() + k);
        (side ? R : L)[p] = label[i];
        freeSlots.push_back({label[i], 0});
        freeSlots.push_back({label[i], 1});
    }
    go(label[0]);
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", pre[i], i + 1 < n ? ' ' : '\n');
    for (int i = 0; i < n; ++i) printf("%d%c", in[i], i + 1 < n ? ' ' : '\n');
}
