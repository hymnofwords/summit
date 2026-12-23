#include <bits/stdc++.h>
#include "minmax.hpp"
using namespace std;

// Fewest comparisons that always name the smallest and largest of n values (exhaustive, small n).
// below[a] is the set of values already known to be larger than a.
int fewest(vector<int>& below, int n, map<vector<int>, int>& memo) {
    const int all = (1 << n) - 1;
    bool low = false, high = false;
    for (int a = 0; a < n; ++a) {
        low = low || below[a] == (all ^ (1 << a));
        bool top = true;
        for (int b = 0; b < n; ++b) top = top && (a == b || (below[b] >> a & 1));
        high = high || top;
    }
    if (low && high) return 0;
    auto it = memo.find(below);
    if (it != memo.end()) return it->second;
    int best = 100;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b) {
            if ((below[a] >> b & 1) || (below[b] >> a & 1)) continue;   // already known
            int worst = 0;
            for (auto [s, t] : {pair{a, b}, pair{b, a}}) {   // record s < t and everything that follows
                vector<int> next = below;
                for (int x = 0; x < n; ++x)
                    if (x == s || (below[x] >> s & 1)) next[x] |= below[t] | (1 << t);
                worst = max(worst, fewest(next, n, memo));
                if (worst + 1 >= best) break;                // this question cannot improve on the best
            }
            best = min(best, worst + 1);
        }
    return memo[below] = best;
}

int main() {
    const vector<int> a = {31, 8, 55, 19, 72, 4};
    int asked = 0;
    cout << "| comparison | values | reply |\n|---|---|---|\n";
    auto [low, high] = minAndMax(6, [&](int i, int j) {
        cout << "| " << ++asked << " | " << a[i] << " and " << a[j] << " | " << (a[i] < a[j] ? "first is smaller" : "second is smaller") << " |\n";
        return a[i] < a[j];
    });
    cout << "\nSmallest " << a[low] << ", largest " << a[high] << ", in " << asked << " comparisons.\n\n";
    cout << "| n | ceil(3n/2) - 2 | best found by exhaustive search | two separate scans | counting bound |\n|---|---|---|---|---|\n";
    for (int n = 2; n <= 6; ++n) {
        vector<int> below(n, 0);
        map<vector<int>, int> memo;
        int count = 0;
        for (double reach = 1; reach < n * (n - 1); reach *= 2) ++count;
        cout << "| " << n << " | " << (3 * n + 1) / 2 - 2 << " | " << fewest(below, n, memo) << " | " << 2 * n - 3 << " | " << count << " |\n";
    }
}
