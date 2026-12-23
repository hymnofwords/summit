// chores: n chores, chore i takes Alice a[i] minutes or Bob b[i] minutes. Exactly k chores go to Alice, the rest to Bob.
// Print the smallest possible total of minutes.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// Start with everything on Bob: total = sum of b. Moving chore i to Alice changes the total by a[i] - b[i].
// The k best moves are the k smallest values of a[i] - b[i], so sort the chores by that derived key.
ll bestTotal(const vector<ll>& a, const vector<ll>& b, int k) {
    int n = (int)a.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return a[i] - b[i] < a[j] - b[j]; });
    ll total = accumulate(b.begin(), b.end(), 0LL);
    for (int t = 0; t < k; ++t) {
        int i = order[t];
        total += a[i] - b[i];
    }
    return total;
}
// [endregion]

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<ll> a(n), b(n);
    for (ll& x : a) scanf("%lld", &x);
    for (ll& x : b) scanf("%lld", &x);
    printf("%lld\n", bestTotal(a, b, k));
}
