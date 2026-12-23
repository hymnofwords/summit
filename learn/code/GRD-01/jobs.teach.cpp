// jobs: n jobs (time, weight). Run one after another. Minimise the sum of weight * finish time.
// Print the cost, then the order (1-based job numbers); equal ratios keep the smaller number first.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> t(n), w(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &t[i], &w[i]);
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) {
        long long left = t[a] * w[b], right = t[b] * w[a];     // t_a / w_a  versus  t_b / w_b, with no division
        if (left != right) return left < right;
        return a < b;
    });
    long long clock = 0, cost = 0;
    for (int i : order) { clock += t[i]; cost += w[i] * clock; }
    printf("%lld\n", cost);
    for (int k = 0; k < n; ++k) printf("%d%c", order[k] + 1, k + 1 < n ? ' ' : '\n');
}
