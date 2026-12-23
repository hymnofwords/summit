#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    int n = (int)(rng() % 7) + 1, dense = (int)(rng() % 4) + 1;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin(), p.end(), rng);
    vector<pair<int, int>> e;
    for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if ((int)(rng() % 5) < dense) e.push_back({p[i], p[j]});
    shuffle(e.begin(), e.end(), rng);
    cout << n << " " << e.size() << "\n";
    for (auto [a, b] : e) cout << a << " " << b << "\n";
}
