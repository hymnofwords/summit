// Shrinking number, contest version.
#include <bits/stdc++.h>
using namespace std;
// [region snippet]
unordered_map<long long, long long> memo;
long long fewest(long long n) {
    if (n <= 1) return 0;
    auto it = memo.find(n);
    if (it != memo.end()) return it->second;
    return memo[n] = min(n % 2 + 1 + fewest(n / 2), n % 3 + 1 + fewest(n / 3));
}
// [endregion]

int main() {
    long long n;
    scanf("%lld", &n);
    printf("%lld\n", fewest(n));
}
