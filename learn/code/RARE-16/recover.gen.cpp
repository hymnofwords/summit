#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), m = R(0, 16), root = R(0, n - 1), top = R(1, 30);
    vector<array<int, 3>> e;
    while (m--) e.push_back({R(0, n - 1), R(0, n - 1), R(0, top)});
    if (R(0, 1))                                        // often force reachability
        for (int v = 0; v < n; ++v)
            if (v != root) e.push_back({R(0, n - 1), v, R(0, top)});
    cout << n << " " << e.size() << " " << root << "\n";
    for (auto& x : e) cout << x[0] << " " << x[1] << " " << x[2] << "\n";
}
