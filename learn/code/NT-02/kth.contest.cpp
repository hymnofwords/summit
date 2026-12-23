// k-th smallest divisor, contest version: one flat array with start offsets instead of a vector for every number.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<int> start(n + 2, 0);
    for (int d = 1; d <= n; ++d)
        for (int m = d; m <= n; m += d) ++start[m + 1];         // first pass: count the divisors of every m
    for (int m = 1; m <= n + 1; ++m) start[m] += start[m - 1];  // start[m] = where the list of m begins
    vector<int> flat(start[n + 1]), fill(start.begin(), start.end());
    for (int d = 1; d <= n; ++d)
        for (int m = d; m <= n; m += d) flat[fill[m]++] = d;    // second pass: write them, smallest d first
    // [endregion]
    while (q--) {
        int x, k;
        scanf("%d %d", &x, &k);
        printf("%d\n", k <= start[x + 1] - start[x] ? flat[start[x] + k - 1] : -1);
    }
}
