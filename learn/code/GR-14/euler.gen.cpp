#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 5);
    vector<pair<int, int>> e;
    for (int c = R(1, 3); c > 0; --c) {
        int start = R(0, 3) ? 0 : R(0, n - 1), at = start;
        for (int k = R(0, 3); k > 0; --k) {
            int to = R(0, n - 1);
            e.push_back({at, to});
            at = to;
        }
        e.push_back({at, start});
    }
    if (R(0, 5) == 0) e.push_back({R(0, n - 1), R(0, n - 1)});
    cout << n << " " << e.size() << "\n";
    for (auto [a, b] : e) cout << a << " " << b << "\n";
}
