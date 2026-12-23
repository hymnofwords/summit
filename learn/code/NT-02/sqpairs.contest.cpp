// Pairs whose product is a perfect square, contest version: remove square divisors with trial division, then sort.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> part(n);
    for (int& x : part) {
        scanf("%d", &x);
        // [region snippet]
        for (int p = 2; (long long)p * p <= x; ++p)
            while (x % (p * p) == 0) x /= p * p;             // take out squares of p; what stays is square-free in p
        // [endregion]
    }
    sort(part.begin(), part.end());
    long long pairs = 0;
    for (int i = 0, j; i < n; i = j) {
        j = i;
        while (j < n && part[j] == part[i]) ++j;
        pairs += (long long)(j - i) * (j - i - 1) / 2;
    }
    printf("%lld\n", pairs);
}
