#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Try every way of repeatedly joining two subtrees; the cost of a join is the weight of the new subtree.
ll go(vector<ll> w) {
    if (w.size() <= 1) return 0;
    ll best = LLONG_MAX;
    for (size_t i = 0; i < w.size(); ++i)
        for (size_t j = i + 1; j < w.size(); ++j) {
            vector<ll> next;
            for (size_t k = 0; k < w.size(); ++k) if (k != i && k != j) next.push_back(w[k]);
            next.push_back(w[i] + w[j]);
            best = min(best, w[i] + w[j] + go(next));
        }
    return best;
}
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> f(n);
    for (ll& x : f) scanf("%lld", &x);
    printf("%lld\n", go(f));
}
