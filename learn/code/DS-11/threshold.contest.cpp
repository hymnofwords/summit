#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// smallest |i - j| with a[i] = x and a[j] = y, for many (x, y)
struct ClosestColours {
    int n, limit;
    vector<vector<int>> where;                       // positions of each colour, increasing
    map<int, vector<int>> table;                     // heavy colour -> answer for every other colour
    ClosestColours(const vector<int>& a, int colours, int bigFrom) : n(a.size()), limit(bigFrom), where(colours) {
        for (int i = 0; i < n; ++i) where[a[i]].push_back(i);
        for (int c = 0; c < colours; ++c) {
            if ((int)where[c].size() < limit) continue;
            vector<int> near(n, INT_MAX / 2), best(colours, INT_MAX / 2);
            for (int i = 0, last = -INT_MAX / 2; i < n; ++i) { if (a[i] == c) last = i; near[i] = i - last; }
            for (int i = n - 1, last = INT_MAX / 2; i >= 0; --i) { if (a[i] == c) last = i; near[i] = min(near[i], last - i); }
            for (int i = 0; i < n; ++i) best[a[i]] = min(best[a[i]], near[i]);
            table[c] = best;
        }
    }
    int query(int x, int y) const {                  // -1 if one colour is absent
        if (where[x].empty() || where[y].empty()) return -1;
        if (auto it = table.find(x); it != table.end()) return it->second[y];
        if (auto it = table.find(y); it != table.end()) return it->second[x];
        int result = INT_MAX;                        // both light: walk the two lists together
        for (size_t i = 0, j = 0; i < where[x].size() && j < where[y].size();) {
            result = min(result, abs(where[x][i] - where[y][j]));
            if (where[x][i] < where[y][j]) ++i;
            else ++j;
        }
        return result;
    }
};
// [endregion]
int main() {
    int n, colours, q;
    cin >> n >> colours >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x, --x;
    ClosestColours solver(a, colours, max(1, (int)sqrt((double)n)));
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << solver.query(x - 1, y - 1) << "\n";
    }
}
