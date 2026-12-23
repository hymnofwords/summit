// Divisors inside the array, contest version: list the divisors of every element in O(sqrt) and look each one up.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    int top = 1;
    for (int& x : a) { scanf("%d", &x); top = max(top, x); }
    vector<int> present(top + 1, 0);
    for (int x : a) ++present[x];
    for (int x : a) {
        // [region snippet]
        long long total = 0;
        for (int d = 1; (long long)d * d <= x; ++d)
            if (x % d == 0) {
                total += present[d];
                if (d != x / d) total += present[x / d];       // the partner divisor, unless it is the same number
            }
        // [endregion]
        printf("%lld\n", total);
    }
}
