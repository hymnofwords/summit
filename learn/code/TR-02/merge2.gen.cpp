#include <bits/stdc++.h>
using namespace std;
// Two random trees on a random split of the labels; n - 2 edges in total.
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 22);
    int n = 2 + (int)(rng() % 8);
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin(), label.end(), rng);
    int cut = 1 + (int)(rng() % (n - 1));
    vector<pair<int, int>> edges;
    auto build = [&](int from, int to) {
        for (int i = from + 1; i < to; ++i) {
            int p = from + (int)(rng() % (i - from));
            if (rng() % 3 == 0) p = i - 1;
            int a = label[i], b = label[p];
            if (rng() % 2) swap(a, b);
            edges.push_back({a, b});
        }
    };
    build(0, cut);
    build(cut, n);
    shuffle(edges.begin(), edges.end(), rng);
    printf("%d\n", n);
    for (auto [a, b] : edges) printf("%d %d\n", a, b);
}
