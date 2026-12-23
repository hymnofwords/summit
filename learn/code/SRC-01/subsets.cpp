// SRC-01.04: every subset, by recursion and by bitmask.
#include <bits/stdc++.h>
using namespace std;

// [region subsets-recursive]
// Decide for each element in turn: leave it out, or take it. Both choices recurse.
void searchSubsets(int k, int n, vector<int>& chosen, vector<vector<int>>& out) {
    if (k == n) {                                   // every element has been decided
        out.push_back(chosen);
        return;
    }
    searchSubsets(k + 1, n, chosen, out);           // leave k out
    chosen.push_back(k);                            // take k
    searchSubsets(k + 1, n, chosen, out);
    chosen.pop_back();                              // undo, so the caller sees the same vector
}
// [endregion]

// [region subsets-bitmask]
// Bit i of the number `mask` says whether element i is in the subset.
vector<vector<int>> subsetsByMask(int n) {
    vector<vector<int>> out;
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<int> subset;
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) subset.push_back(i);
        out.push_back(subset);
    }
    return out;
}
// [endregion]

// [region best-bundle]
// Best total value of a set of items whose total weight is at most `limit` (n up to about 20).
long long bestBundle(const vector<int>& weight, const vector<int>& value, int limit) {
    int n = weight.size();
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long w = 0, v = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) { w += weight[i]; v += value[i]; }
        if (w <= limit) best = max(best, v);        // test the candidate, keep the best
    }
    return best;
}
// [endregion]

// [region pruned]
// Count subsets whose sum is at most `limit` (all numbers positive). Carry the sum, and stop a branch
// as soon as the sum is over the limit: adding more positive numbers can never bring it back down.
void countSmall(const vector<int>& a, int k, long long sum, long long limit, long long& found, long long& calls) {
    ++calls;
    if (sum > limit) return;                        // prune: no subset below this node can be valid
    if (k == (int)a.size()) { ++found; return; }
    countSmall(a, k + 1, sum, limit, found, calls);
    countSmall(a, k + 1, sum + a[k], limit, found, calls);
}
// [endregion]

static string show(const vector<int>& s) {
    string r = "{";
    for (size_t i = 0; i < s.size(); ++i) r += (i ? ", " : "") + to_string(s[i]);
    return r + "}";
}

int main() {
    int n = 3;
    vector<vector<int>> rec, mask = subsetsByMask(n);
    vector<int> chosen;
    searchSubsets(0, n, chosen, rec);
    cout << "| step | recursion (leave out first) | mask | binary | by bitmask |\n|---:|---|---:|:---:|---|\n";
    for (int i = 0; i < (1 << n); ++i) {
        string bin;
        for (int b = n - 1; b >= 0; --b) bin += (i >> b & 1) ? '1' : '0';
        cout << "| " << i + 1 << " | " << show(rec[i]) << " | " << i << " | " << bin << " | " << show(mask[i]) << " |\n";
    }
    for (int m = 0; m <= 10; ++m) {
        vector<vector<int>> a, b = subsetsByMask(m);
        vector<int> c;
        searchSubsets(0, m, c, a);
        assert(a.size() == (1u << m) && b.size() == (1u << m));
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        assert(a == b);
    }
    cout << "\nboth methods give the same 2^n subsets for every n from 0 to 10\n";
    cout << "\n| n (numbers 1 to n) | limit | subsets with sum at most limit | calls with pruning | calls without pruning |\n|---:|---:|---:|---:|---:|\n";
    for (auto [m, limit] : vector<pair<int, int>>{{10, 10}, {16, 20}, {20, 25}}) {
        vector<int> v(m);
        iota(v.begin(), v.end(), 1);
        long long found = 0, calls = 0;
        countSmall(v, 0, 0, limit, found, calls);
        long long check = 0;
        for (int bits = 0; bits < (1 << m); ++bits) {
            long long sum = 0;
            for (int i = 0; i < m; ++i) if (bits >> i & 1) sum += v[i];
            check += sum <= limit;
        }
        assert(found == check);
        cout << "| " << m << " | " << limit << " | " << found << " | " << calls << " | " << (2LL << m) - 1 << " |\n";
    }
    vector<int> weight = {4, 3, 5, 2, 6}, value = {7, 4, 9, 3, 10};
    cout << "\nitems (weight, value): ";
    for (size_t i = 0; i < weight.size(); ++i) cout << "(" << weight[i] << ", " << value[i] << ") ";
    cout << "\n| weight limit | best value |\n|---:|---:|\n";
    for (int limit : {0, 2, 5, 8, 10, 20}) cout << "| " << limit << " | " << bestBundle(weight, value, limit) << " |\n";
    assert(bestBundle(weight, value, 10) == 17 && bestBundle(weight, value, 0) == 0);
}
