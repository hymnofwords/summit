#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), k = R(1, min(n, 5)), m = R(0, 14);
    vector<array<int, 3>> e;
    if (R(0, 4))
        for (int v = 1; v < n; ++v) e.push_back({R(0, v - 1), v, R(0, 20)});
    while (m--) e.push_back({R(0, n - 1), R(0, n - 1), R(0, 20)});
    cout << n << " " << e.size() << " " << k << "\n";
    for (auto [a, b, w] : e) cout << a << " " << b << " " << w << "\n";
    vector<int> v(n);
    iota(v.begin(), v.end(), 0);
    shuffle(v.begin(), v.end(), rng);
    for (int i = 0; i < k; ++i) cout << v[i] << " ";
    cout << "\n";
}
