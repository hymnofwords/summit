// coins: n distinct coin values in increasing order, the first one equal to 1. To pay an amount, the greedy cashier always hands over the largest
// coin that still fits. Print the smallest amount for which the cashier uses more coins than the best possible payment, or -1 if there is none.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// A counterexample, if there is one, exists below c[n-2] + c[n-1] (the two largest coins), so it is enough to look at the amounts up to there.
int smallestGreedyFailure(const vector<int>& c) {
    int n = (int)c.size();
    if (n < 3) return -1;                                    // one or two coins starting at 1 are always paid greedily in the best way
    int limit = c[n - 2] + c[n - 1];
    vector<int> best(limit + 1, INT_MAX);                    // best[x] = fewest coins that pay x
    best[0] = 0;
    for (int x = 1; x <= limit; ++x)
        for (int coin : c)
            if (coin <= x && best[x - coin] + 1 < best[x]) best[x] = best[x - coin] + 1;
    for (int x = 1; x <= limit; ++x) {
        int greedy = 0, rest = x;
        for (int j = n - 1; j >= 0; --j) { greedy += rest / c[j]; rest %= c[j]; }
        if (greedy > best[x]) return x;
    }
    return -1;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<int> c(n);
    for (int& x : c) scanf("%d", &x);
    printf("%d\n", smallestGreedyFailure(c));
}
