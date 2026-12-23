#include <bits/stdc++.h>
using namespace std;
// How many different numbers does the memoised shrinking recursion ever look at?
unordered_map<long long, long long> memo;
long long fewest(long long n) {
    if (n <= 1) return 0;
    auto it = memo.find(n);
    if (it != memo.end()) return it->second;
    return memo[n] = min(n % 2 + 1 + fewest(n / 2), n % 3 + 1 + fewest(n / 3));
}
int main() {
    printf("| n | fewest moves | numbers memoised | log2(n)^2 / 2 for comparison |\n|---:|---:|---:|---:|\n");
    for (long long n : {1000LL, 1000000LL, 1000000000LL, 1000000000000LL, 1000000000000000000LL}) {
        memo.clear();
        long long r = fewest(n);
        double l = log2((double)n);
        printf("| %lld | %lld | %zu | %.0f |\n", n, r, memo.size(), l * l / 2);
    }
}
