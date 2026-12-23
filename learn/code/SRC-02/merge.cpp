// SRC-02.03: two sorted lists, one pointer in each.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region merge]
// Merge two sorted lists into one sorted list. On a tie the value from a goes first (stable).
vector<ll> mergeSorted(const vector<ll>& a, const vector<ll>& b) {
    vector<ll> out;
    out.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (b[j] < a[i]) out.push_back(b[j++]);
        else out.push_back(a[i++]);
    }
    while (i < a.size()) out.push_back(a[i++]);       // one list is empty: copy what is left of the other
    while (j < b.size()) out.push_back(b[j++]);
    return out;
}
// [endregion]

// [region set-operations]
// Distinct values in both lists, in either list, and only in a. Both lists are sorted, duplicates allowed.
// Each round takes the smallest value still waiting, and swallows all its copies from both lists.
struct SetOps { vector<ll> both, either, onlyA; };
SetOps setOperations(const vector<ll>& a, const vector<ll>& b) {
    SetOps r;
    size_t i = 0, j = 0;
    while (i < a.size() || j < b.size()) {
        ll x = (j == b.size() || (i < a.size() && a[i] < b[j])) ? a[i] : b[j];
        bool inA = false, inB = false;
        while (i < a.size() && a[i] == x) { inA = true; ++i; }
        while (j < b.size() && b[j] == x) { inB = true; ++j; }
        r.either.push_back(x);
        if (inA && inB) r.both.push_back(x);
        if (inA && !inB) r.onlyA.push_back(x);
    }
    return r;
}
// [endregion]

// [region count-across]
// How many pairs (i, j) have a[i] < b[j]? Both lists sorted. For each b[j], the number of smaller a values only grows.
ll pairsLess(const vector<ll>& a, const vector<ll>& b) {
    ll count = 0;
    size_t i = 0;
    for (ll y : b) {
        while (i < a.size() && a[i] < y) ++i;      // i = how many values of a are smaller than y
        count += (ll)i;
    }
    return count;
}
// [endregion]

// [region closest-across]
// Smallest |a[i] - b[j]| over both lists (sorted, both non-empty).
ll closestAcross(const vector<ll>& a, const vector<ll>& b) {
    size_t i = 0, j = 0;
    ll best = LLONG_MAX;
    while (i < a.size() && j < b.size()) {
        best = min(best, llabs(a[i] - b[j]));
        if (a[i] < b[j]) ++i;
        else ++j;
    }
    return best;
}
// [endregion]

int main() {
    vector<ll> a = {1, 4, 4, 9, 12}, b = {2, 4, 7, 12, 15, 20};
    cout << "Merging 1 4 4 9 12 with 2 4 7 12 15 20:\n\n| step | i | j | a[i] | b[j] | taken |\n|---:|---:|---:|---:|---:|---|\n";
    {
        size_t i = 0, j = 0;
        int step = 1;
        while (i < a.size() && j < b.size()) {
            bool fromB = b[j] < a[i];
            cout << "| " << step++ << " | " << i << " | " << j << " | " << a[i] << " | " << b[j] << " | " << (fromB ? b[j] : a[i]) << (fromB ? " from b" : " from a") << " |\n";
            if (fromB) ++j; else ++i;
        }
        cout << "\nOne list ran out (a has " << a.size() - i << " left, b has " << b.size() - j << " left): copy the rest.\n\n";
    }
    auto merged = mergeSorted(a, b);
    cout << "Merged: ";
    for (ll v : merged) cout << v << " ";
    cout << "\n\n";
    assert(merged == (vector<ll>{1, 2, 4, 4, 4, 7, 9, 12, 12, 15, 20}));

    auto ops = setOperations(a, b);
    cout << "| set | values |\n|---|---|\n";
    auto row = [](const char* name, const vector<ll>& v) { cout << "| " << name << " | "; for (ll x : v) cout << x << " "; cout << "|\n"; };
    row("in both", ops.both); row("in either", ops.either); row("only in the first", ops.onlyA);
    assert(ops.both == (vector<ll>{4, 12}));
    assert(ops.either == (vector<ll>{1, 2, 4, 7, 9, 12, 15, 20}));
    assert(ops.onlyA == (vector<ll>{1, 9}));
    cout << "\n";

    cout << "| b[j] | smaller values in a | running total |\n|---:|---:|---:|\n";
    {
        size_t i = 0;
        ll total = 0;
        for (ll y : b) {
            while (i < a.size() && a[i] < y) ++i;
            total += (ll)i;
            cout << "| " << y << " | " << i << " | " << total << " |\n";
        }
        assert(total == 19 && pairsLess(a, b) == 19);
    }
    cout << "\nPairs with a[i] < b[j]: " << pairsLess(a, b) << ".\n\n";
    assert(closestAcross(a, b) == 0);
    vector<ll> c = {10, 31, 50}, d = {20, 27, 70};
    assert(closestAcross(c, d) == 4);
    cout << "Closest values across 10 31 50 and 20 27 70: gap " << closestAcross(c, d) << ".\n\n";

    mt19937_64 rng(251);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 8, m = 1 + rng() % 8;
        vector<ll> x(n), y(m);
        for (ll& v : x) v = (ll)(rng() % 12) - 4;
        for (ll& v : y) v = (ll)(rng() % 12) - 4;
        sort(x.begin(), x.end()); sort(y.begin(), y.end());
        vector<ll> expect;
        merge(x.begin(), x.end(), y.begin(), y.end(), back_inserter(expect));
        assert(mergeSorted(x, y) == expect);
        set<ll> sx(x.begin(), x.end()), sy(y.begin(), y.end()), both, either, onlyA;
        set_intersection(sx.begin(), sx.end(), sy.begin(), sy.end(), inserter(both, both.begin()));
        set_union(sx.begin(), sx.end(), sy.begin(), sy.end(), inserter(either, either.begin()));
        set_difference(sx.begin(), sx.end(), sy.begin(), sy.end(), inserter(onlyA, onlyA.begin()));
        auto r = setOperations(x, y);
        { set<ll> g(r.both.begin(), r.both.end()); assert(g == both && r.both.size() == both.size()); }
        { set<ll> g(r.either.begin(), r.either.end()); assert(g == either && r.either.size() == either.size()); }
        { set<ll> g(r.onlyA.begin(), r.onlyA.end()); assert(g == onlyA && r.onlyA.size() == onlyA.size()); }
        ll less = 0, gap = LLONG_MAX;
        for (ll u : x) for (ll v : y) { less += u < v; gap = min(gap, llabs(u - v)); }
        assert(pairsLess(x, y) == less && closestAcross(x, y) == gap);
    }
    cout << "All four routines matched the standard library and double loops on 3000 random pairs of lists.\n";
}
