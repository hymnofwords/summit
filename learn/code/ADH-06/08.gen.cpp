#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int len = 1 + rng() % 12, n = 1 + rng() % min(len + 1, 7);
    vector<int> p(len + 1);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin(), p.end(), rng);
    cout << len << ' ' << n << '\n';
    for (int i = 0; i < n; ++i) cout << p[i] << ' ' << "LR"[rng() % 2] << '\n';
}
