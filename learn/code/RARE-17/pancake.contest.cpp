#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// fewest prefix reversals that sort a permutation of 1..n
struct Pancakes {
    vector<int> a;
    int limit = 0;
    int gaps() const {                                   // neighbours whose sizes are not consecutive
        int n = a.size(), count = 0;
        for (int i = 0; i < n; ++i) {
            int below = i + 1 < n ? a[i + 1] : n + 1;    // the plate acts as pancake n + 1
            count += abs(a[i] - below) != 1;
        }
        return count;
    }
    bool dfs(int g, int last) {
        int h = gaps();
        if (g + h > limit) return false;
        if (is_sorted(a.begin(), a.end())) return true;
        for (int k = 2; k <= (int)a.size(); ++k) {
            if (k == last) continue;                     // the same flip twice does nothing
            reverse(a.begin(), a.begin() + k);
            bool found = dfs(g + 1, k);
            reverse(a.begin(), a.begin() + k);
            if (found) return true;
        }
        return false;
    }
    int solve() {
        for (limit = gaps(); !dfs(0, 0); ++limit) {}
        return limit;
    }
};
// [endregion]
int main() {
    int n;
    cin >> n;
    Pancakes p;
    p.a.resize(n);
    for (int& x : p.a) cin >> x;
    cout << p.solve() << "\n";
}
