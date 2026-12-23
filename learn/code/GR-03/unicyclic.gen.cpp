#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000083 + 210);
    int n = 1 + rng() % 10, shape = rng() % 3;
    vector<pair<int, int>> e;
    for (int v = 2; v <= n; ++v) e.push_back({v, shape == 0 ? v - 1 : shape == 1 ? 1 : 1 + (int)(rng() % (v - 1))});
    int a = 1 + rng() % n, b = rng() % 4 == 0 ? a : 1 + (int)(rng() % n);
    e.push_back({a, b});
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin(), label.end(), rng);
    shuffle(e.begin(), e.end(), rng);
    printf("%d\n", n);
    for (auto [x, y] : e) printf("%d %d\n", label[x - 1], label[y - 1]);
}
