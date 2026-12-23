#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    int cells = n * n;
    long long total = 1;
    for (int i = 0; i < cells; ++i) total *= k;
    set<vector<int>> seen;
    for (long long code = 0; code < total; ++code) {
        long long x = code;
        vector<int> g(cells);
        for (int& c : g) c = x % k, x /= k;
        vector<int> best = g, cur = g;
        for (int t = 0; t < 3; ++t) {
            vector<int> nx(cells);
            for (int r = 0; r < n; ++r)
                for (int c = 0; c < n; ++c) nx[c * n + (n - 1 - r)] = cur[r * n + c];
            cur = nx;
            best = min(best, cur);
        }
        seen.insert(best);
    }
    cout << seen.size() % 1000000007 << "\n";
}
