#include <bits/stdc++.h>
#include "liar.hpp"
using namespace std;

// Worst number of questions over every reply sequence that keeps some value possible.
int worst(const Ledger& g, int asked, int budget) {
    if (g.alive() <= 1) return asked;
    const int m = chooseThreshold(g, budget - asked);
    int result = asked;
    for (bool yes : {true, false}) {
        Ledger next = g;
        next.apply(m, yes);
        if (next.alive() == 0) continue;                     // the judge would have lied twice
        result = max(result, worst(next, asked + 1, budget));
    }
    return result;
}
// Plain halving that asks each question twice and breaks a disagreement with a third.
int twiceWorst(int n) {
    int halvings = 0;
    while ((1 << halvings) < n) ++halvings;
    return n == 1 ? 0 : 2 * halvings + 1;
}
// Best possible number of threshold questions: minimax over ledgers, small n only.
int best(const Ledger& g, map<vector<int>, int>& memo) {
    if (g.alive() <= 1) return 0;
    auto it = memo.find(g.lies);
    if (it != memo.end()) return it->second;
    int result = 1000;
    for (int m = 1; m + 1 < static_cast<int>(g.lies.size()); ++m) {
        Ledger a = g, b = g;
        a.apply(m, true); b.apply(m, false);
        if (a.lies == g.lies || b.lies == g.lies) continue;  // a reply that teaches nothing
        int cost = 0;
        for (const Ledger* x : {&a, &b})
            if (x->alive() > 0) cost = max(cost, best(*x, memo));
        result = min(result, cost + 1);
    }
    return memo[g.lies] = result;
}

int main() {
    // One game on 1..12 with secret 9; the judge lies on the second question.
    const int n = 12, secret = 9, lieAt = 2, budget = countingBound(n) + 1;
    Ledger g(n);
    cout << "| question | asked | reply | clean values | one-lie values |\n|---|---|---|---|---|\n";
    auto list = [&](int lies) {
        string s;
        for (int v = 1; v <= n; ++v) if (g.lies[v] == lies) s += (s.empty() ? "" : " ") + to_string(v);
        return s.empty() ? string("none") : s;
    };
    for (int q = 1; g.alive() > 1; ++q) {
        const int m = chooseThreshold(g, budget - (q - 1));
        bool yes = secret <= m;
        if (q == lieAt) yes = !yes;
        g.apply(m, yes);
        cout << "| " << q << " | x <= " << m << " ? | " << (yes ? "yes" : "no") << (q == lieAt ? " (false)" : "") << " | "
             << list(0) << " | " << list(1) << " |\n";
    }
    cout << "\nSurvivor: " << g.survivor() << ".\n\n";

    cout << "| n | counting bound | weighted rule, worst case | best threshold strategy | ask twice |\n|---|---|---|---|---|\n";
    for (int size : {2, 3, 4, 6, 8, 12, 16, 24, 64, 100, 128, 500, 1000}) {
        int w = 0;
        for (int extra = 0; ; ++extra) {                     // try budgets from the bound upward
            const int b = countingBound(size) + extra;
            w = worst(Ledger(size), 0, b);
            if (w <= b) break;
        }
        string opt = "not computed";
        if (size <= 24) { map<vector<int>, int> memo; opt = to_string(best(Ledger(size), memo)); }
        cout << "| " << size << " | " << countingBound(size) << " | " << w << " | " << opt << " | " << twiceWorst(size) << " |\n";
    }
    // Largest gap between the smallest budget that works and the counting bound, over all n up to 600.
    int maxGap = 0;
    for (int size = 2; size <= 600; ++size)
        for (int extra = 0; ; ++extra) {
            const int b = countingBound(size) + extra;
            if (worst(Ledger(size), 0, b) <= b) { maxGap = max(maxGap, extra); break; }
        }
    cout << "\nFor every n from 2 to 600 the weighted rule needs at most " << maxGap << " question(s) above the counting bound.\n";
}
