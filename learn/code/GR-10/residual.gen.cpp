#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 6), m = R(0, 10);
    vector<array<int, 4>> a(m);
    for (auto& e : a) e = {R(0, n - 1), R(0, n - 1), R(1, 5), 0};
    for (int round = R(0, 6); round > 0; --round) {          // push one unit along random residual walks
        vector<pair<int, int>> path;
        vector<bool> seen(n, false);
        int x = 0;
        seen[0] = true;
        while (x != n - 1) {
            vector<pair<int, int>> next;
            for (int i = 0; i < m; ++i) {
                if (a[i][0] == x && !seen[a[i][1]] && a[i][3] < a[i][2]) next.push_back({i, 1});
                if (a[i][1] == x && !seen[a[i][0]] && a[i][3] > 0) next.push_back({i, -1});
            }
            if (next.empty()) break;
            auto step = next[R(0, (int)next.size() - 1)];
            path.push_back(step);
            x = step.second > 0 ? a[step.first][1] : a[step.first][0];
            seen[x] = true;
        }
        if (x == n - 1)
            for (auto [i, d] : path) a[i][3] += d;
    }
    if (m > 0 && R(0, 4) == 0) a[R(0, m - 1)][3] += R(0, 1) ? 1 : -1;
    cout << n << " " << m << "\n";
    for (auto& e : a) cout << e[0] + 1 << " " << e[1] + 1 << " " << e[2] << " " << e[3] << "\n";
}
