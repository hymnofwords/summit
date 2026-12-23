#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8);
    vector<pair<int, int>> e;
    for (int v = 2; v <= n; ++v) e.push_back({R(1, v - 1), v});
    int more = n > 1 ? R(0, 12) : 0;
    while (more-- > 0 && (int)e.size() < 12) {
        int a = R(1, n), b = R(1, n);
        if (a != b) e.push_back({a, b});
    }
    shuffle(e.begin(), e.end(), rng);
    cout << n << " " << e.size() << "\n";
    for (auto [a, b] : e) cout << a << " " << b << "\n";
    int q = 6;
    cout << q << "\n";
    while (q--) cout << R(1, n) << " " << R(1, n) << "\n";
}
