// SRC-04.05: subsets and combinations by recursion: for each item, take it or skip it.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region take-or-skip]
// Every subset of {1, ..., n}, listed by deciding items 1, 2, ..., n in turn: first "skip", then "take".
void allSubsets(int i, int n, vector<int>& chosen, vector<vector<int>>& out) {
    if (i > n) { out.push_back(chosen); return; }
    allSubsets(i + 1, n, chosen, out);        // skip i
    chosen.push_back(i);                      // take i
    allSubsets(i + 1, n, chosen, out);
    chosen.pop_back();                        // undo
}
// [endregion]

// [region combinations]
// All ways to pick k numbers from 1..n, in increasing order inside each list and in dictionary order between lists.
// `next` is the smallest value still allowed. The loop upper bound n - (k - size) + 1 stops early when there are
// not enough values left to fill the list: that is the pruning.
void combinations(int next, int n, int k, vector<int>& chosen, vector<vector<int>>& out) {
    if ((int)chosen.size() == k) { out.push_back(chosen); return; }
    int need = k - (int)chosen.size();
    for (int v = next; v <= n - need + 1; ++v) {
        chosen.push_back(v);
        combinations(v + 1, n, k, chosen, out);
        chosen.pop_back();
    }
}
// [endregion]

// [region count-and-first]
// Among the k-subsets of 1..n, count those whose sum is divisible by m, and remember the first in dictionary order.
struct Divisible {
    int n, k, m;
    ll count = 0;
    vector<int> first, chosen;
    Divisible(int nn, int kk, int mm) : n(nn), k(kk), m(mm) {}
    void go(int next, int sum) {
        if ((int)chosen.size() == k) {
            if (sum % m == 0) { if (count == 0) first = chosen; ++count; }
            return;
        }
        int need = k - (int)chosen.size();
        for (int v = next; v <= n - need + 1; ++v) {
            chosen.push_back(v);
            go(v + 1, sum + v);
            chosen.pop_back();
        }
    }
};
// [endregion]

// [region mask-check]
// A second opinion with masks: all 2^n subsets, keep those with exactly k bits.
vector<vector<int>> bruteCombinations(int n, int k) {
    vector<vector<int>> out;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        vector<int> v;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) v.push_back(i + 1);
        out.push_back(v);
    }
    sort(out.begin(), out.end());
    return out;
}
// [endregion]

static string show(const vector<int>& v) { string s = "{"; for (size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + to_string(v[i]); return s + "}"; }

int main() {
    vector<vector<int>> subs;
    vector<int> chosen;
    allSubsets(1, 3, chosen, subs);
    cout << "All 8 subsets of {1, 2, 3} in the order of the search (skip first, then take):\n\n";
    for (auto& s : subs) cout << "- " << show(s) << "\n";
    assert(subs.size() == 8);

    vector<vector<int>> combos;
    chosen.clear();
    combinations(1, 5, 3, chosen, combos);
    cout << "\nPicking 3 of 1..5 (" << combos.size() << " ways):\n\n";
    for (auto& c : combos) cout << "- " << show(c) << "\n";
    assert(combos == bruteCombinations(5, 3) && combos.size() == 10);

    cout << "\nNumber of combinations, from the search and from Pascal's triangle:\n\n| n | k = 0 | k = 1 | k = 2 | k = 3 | k = 4 |\n|---:|---:|---:|---:|---:|---:|\n";
    ll pascal[12][12] = {};
    for (int n = 0; n < 12; ++n) { pascal[n][0] = 1; for (int k = 1; k <= n; ++k) pascal[n][k] = pascal[n - 1][k - 1] + (k <= n - 1 ? pascal[n - 1][k] : 0); }
    for (int n = 4; n <= 8; ++n) {
        cout << "| " << n << " |";
        for (int k = 0; k <= 4; ++k) {
            vector<vector<int>> out;
            vector<int> c;
            combinations(1, n, k, c, out);
            cout << " " << out.size() << " |";
            assert((ll)out.size() == pascal[n][k]);
        }
        cout << "\n";
    }

    Divisible d(10, 3, 5);
    d.go(1, 0);
    cout << "\nTriples from 1..10 with a sum divisible by 5: " << d.count << " of them, the first is " << show(d.first) << ".\n";
    ll slow = 0;
    for (auto& c : bruteCombinations(10, 3)) slow += accumulate(c.begin(), c.end(), 0) % 5 == 0;
    assert(d.count == slow && d.first == (vector<int>{1, 2, 7}));

    long long checked = 0;
    for (int n = 0; n <= 12; ++n)
        for (int k = 0; k <= n; ++k, ++checked) {
            vector<vector<int>> out;
            vector<int> c;
            combinations(1, n, k, c, out);
            assert(out == bruteCombinations(n, k));
            for (int m = 2; m <= 4; ++m) {
                Divisible dd(n, k, m);
                dd.go(1, 0);
                ll sl = 0;
                for (auto& x : out) sl += accumulate(x.begin(), x.end(), 0) % m == 0;
                assert(dd.count == sl);
            }
        }
    cout << "\nThe recursion matched the mask loop for every n up to 12 and every k (" << checked << " pairs), including the divisible-sum counts.\n";
}
