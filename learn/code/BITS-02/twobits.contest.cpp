// Sums of at most two powers of two, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, count = 0;
    scanf("%d", &n);
    while (n--) {
        unsigned long long a;
        scanf("%llu", &a);
        // [region snippet]
        count += popcount(a) <= 2;
        // [endregion]
    }
    printf("%d\n", count);
}
