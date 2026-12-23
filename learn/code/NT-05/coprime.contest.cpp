#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// number of pairs (i, j), 1 <= i <= n, 1 <= j <= m, with gcd(i, j) = 1
long long coprimePairs(int n, int m) {
    int top = min(n, m);
    vector<int> mu(top + 1, 0);
    mu[1] = 1;
    for (int d = 1; d <= top; ++d)                // sum of mu over divisors of x is 0 for x > 1
        for (int x = 2 * d; x <= top; x += d) mu[x] -= mu[d];
    long long total = 0;
    for (int d = 1; d <= top; ++d) total += 1LL * mu[d] * (n / d) * (m / d);
    return total;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    cout << coprimePairs(n, m) << "\n";
}
