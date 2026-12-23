#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8);
    vector<vector<int>> cliqueOf(n);
    vector<pair<int, int>> edges;
    for (int v = 0; v < n; ++v) {
        vector<int> mine{v};
        if (v > 0 && R(0, 5)) {
            for (int u : cliqueOf[R(0, v - 1)])
                if (R(0, 3)) edges.push_back({u, v}), mine.push_back(u);
        }
        cliqueOf[v] = mine;
    }
    if (R(0, 1)) {
        edges.clear();
        int density = R(1, 4);
        for (int a = 0; a < n; ++a)
            for (int b = a + 1; b < n; ++b)
                if (R(0, 4) < density) edges.push_back({a, b});
    }
    vector<int> name(n);
    iota(name.begin(), name.end(), 1);
    shuffle(name.begin(), name.end(), rng);
    shuffle(edges.begin(), edges.end(), rng);
    
    cout << n << " " << edges.size() << "\n";
    for (auto [a, b] : edges) cout << name[a] << " " << name[b] << "\n";
}
