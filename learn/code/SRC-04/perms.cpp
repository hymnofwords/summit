// SRC-04.04: generating permutations, and cutting the search when a rule is already broken.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region used-array]
// All permutations of 1..n in dictionary order. `used[v]` says whether v is already in the partial list.
struct Perms {
    int n;
    vector<int> current;
    vector<char> used;
    vector<vector<int>> all;
    explicit Perms(int size) : n(size), used(size + 1, 0) {}
    void go() {
        if ((int)current.size() == n) { all.push_back(current); return; }
        for (int v = 1; v <= n; ++v) {
            if (used[v]) continue;
            used[v] = 1;
            current.push_back(v);
            go();
            current.pop_back();
            used[v] = 0;
        }
    }
};
// [endregion]

// [region swap-method]
// The same permutations built in place by swapping: position i takes each of the values still to the right of it.
// No `used` array is needed, but the order is not dictionary order.
void permuteBySwaps(vector<int>& p, int i, vector<vector<int>>& out) {
    if (i == (int)p.size()) { out.push_back(p); return; }
    for (int j = i; j < (int)p.size(); ++j) {
        swap(p[i], p[j]);
        permuteBySwaps(p, i + 1, out);
        swap(p[i], p[j]);
    }
}
// [endregion]

// [region with-a-rule]
// Count the permutations of 1..n with no fixed point (nobody in their own place), stopping a branch as soon as
// a value lands on its own position. Then, a second rule: total displacement sum |p_i - i| at most limit,
// with the running total as the cut-off.
struct Rules {
    int n;
    vector<char> used;
    ll derangements = 0, withinLimit = 0, callsA = 0, callsB = 0;
    int limit;
    Rules(int size, int lim) : n(size), used(size + 1, 0), limit(lim) {}
    void noFixed(int pos) {
        ++callsA;
        if (pos > n) { ++derangements; return; }
        for (int v = 1; v <= n; ++v) {
            if (used[v] || v == pos) continue;                    // cut: v would sit in its own place
            used[v] = 1;
            noFixed(pos + 1);
            used[v] = 0;
        }
    }
    void displaced(int pos, int total) {
        ++callsB;
        if (pos > n) { ++withinLimit; return; }
        for (int v = 1; v <= n; ++v) {
            if (used[v]) continue;
            int t = total + abs(v - pos);
            if (t > limit) continue;                              // cut: already too much displacement
            used[v] = 1;
            displaced(pos + 1, t);
            used[v] = 0;
        }
    }
};
// [endregion]

// [region library-order]
// The standard library walks all permutations in dictionary order as well.
vector<vector<int>> viaNextPermutation(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    vector<vector<int>> out;
    do out.push_back(p); while (next_permutation(p.begin(), p.end()));
    return out;
}
// [endregion]

static string show(const vector<int>& p) { string s; for (int v : p) s += to_string(v); return s; }

int main() {
    Perms P(3);
    P.go();
    cout << "Permutations of 1 2 3 by the used-array search, then by swapping:\n\n| used-array (dictionary order) | swap method |\n|---|---|\n";
    vector<int> p = {1, 2, 3};
    vector<vector<int>> sw;
    permuteBySwaps(p, 0, sw);
    for (size_t i = 0; i < P.all.size(); ++i) cout << "| " << show(P.all[i]) << " | " << show(sw[i]) << " |\n";
    assert(P.all == viaNextPermutation(3));
    {
        auto a = sw, b = P.all;
        sort(a.begin(), a.end());
        assert(a == b);                                           // same set, different order
    }

    cout << "\nCounts, with the number of calls the rules need:\n\n| n | n! | no fixed point | calls | displacement at most n | calls |\n|---:|---:|---:|---:|---:|---:|\n";
    const ll derange[] = {1, 0, 1, 2, 9, 44, 265, 1854, 14833};
    ll fact = 1;
    for (int n = 1; n <= 8; ++n) {
        fact *= n;
        Rules r(n, n);
        r.noFixed(1);
        fill(r.used.begin(), r.used.end(), 0);
        r.displaced(1, 0);
        cout << "| " << n << " | " << fact << " | " << r.derangements << " | " << r.callsA << " | " << r.withinLimit << " | " << r.callsB << " |\n";
        assert(r.derangements == derange[n]);
        ll slow = 0, slow2 = 0;
        for (auto& q : viaNextPermutation(n)) {
            bool fixed = false;
            int disp = 0;
            for (int i = 0; i < n; ++i) { fixed |= q[i] == i + 1; disp += abs(q[i] - (i + 1)); }
            slow += !fixed;
            slow2 += disp <= n;
        }
        assert(slow == r.derangements && slow2 == r.withinLimit);
    }
    cout << "\nBoth rules matched a full scan of all permutations for every n from 1 to 8.\n";
}
