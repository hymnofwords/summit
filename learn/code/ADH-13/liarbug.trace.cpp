// Two tempting rules, each run against every possible lie position and secret.
#include <bits/stdc++.h>
#include "liar.hpp"
using namespace std;

// Plain halving that believes every reply.
string plain(int n, int secret, int lieAt) {
    int lo = 1, hi = n, q = 0;
    while (lo < hi) {
        const int mid = (lo + hi) / 2;
        bool yes = secret <= mid;
        if (++q == lieAt) yes = !yes;
        if (yes) hi = mid; else lo = mid + 1;
    }
    return to_string(lo);
}
// Split the living values by their number, ignoring how many lies each has used.
int byCountWorst(const Ledger& g, int asked) {
    if (g.alive() <= 1) return asked;
    const int n = static_cast<int>(g.lies.size()) - 1, total = g.alive();
    int m = 1, bestGap = INT_MAX, prefix = 0;
    for (int v = 1; v < n; ++v) {
        prefix += g.lies[v] < 2;
        if (abs(total - 2 * prefix) < bestGap) { bestGap = abs(total - 2 * prefix); m = v; }
    }
    int result = asked;
    for (bool yes : {true, false}) {
        Ledger next = g;
        next.apply(m, yes);
        if (next.alive()) result = max(result, byCountWorst(next, asked + 1));
    }
    return result;
}
int weightedWorst(const Ledger& g, int asked, int budget) {
    if (g.alive() <= 1) return asked;
    const int m = chooseThreshold(g, budget - asked);
    int result = asked;
    for (bool yes : {true, false}) {
        Ledger next = g;
        next.apply(m, yes);
        if (next.alive()) result = max(result, weightedWorst(next, asked + 1, budget));
    }
    return result;
}

int main() {
    cout << "| rule | smallest failing case | what happens |\n|---|---|---|\n";
    bool shown = false;
    for (int n = 2; n <= 8 && !shown; ++n)
        for (int s = 1; s <= n && !shown; ++s)
            if (plain(n, s, 1) != to_string(s)) {
                cout << "| believe every reply | n = " << n << ", secret " << s << ", first reply false | answers " << plain(n, s, 1) << " |\n";
                shown = true;
            }
    cout << "\n| n | split by number of values, worst case | split by weight, worst case |\n|---|---|---|\n";
    for (int n : {8, 16, 64, 100, 500}) {
        int b = countingBound(n);
        while (weightedWorst(Ledger(n), 0, b) > b) ++b;
        cout << "| " << n << " | " << byCountWorst(Ledger(n), 0) << " | " << b << " |\n";
    }
}
