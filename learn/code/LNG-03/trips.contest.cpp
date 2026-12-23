// LNG-03.04 Example 1, contest version with scanf.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region trips]
    long long n = 0, sum = 0, best = 0, x;
    while (scanf("%lld", &x) == 1) {   // scanf returns how many values it read
        n++;
        sum += x;
        best = max(best, x);
    }
    printf("%lld %lld %lld\n", n, sum, best);
    // [endregion]
}
