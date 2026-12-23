// Numbers whose neighbouring digits differ by at most one, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int d;
    scanf("%d", &d);
    const long long MOD = 1000000007;
    // [region snippet]
    vector<long long> ending(10, 1);
    ending[0] = 0;
    for (int length = 2; length <= d; ++length) {
        vector<long long> next(10, 0);
        for (int x = 0; x <= 9; ++x)
            for (int before = max(0, x - 1); before <= min(9, x + 1); ++before) next[x] = (next[x] + ending[before]) % MOD;
        ending.swap(next);
    }
    // [endregion]
    long long total = 0;
    for (long long c : ending) total += c;
    printf("%lld\n", total % MOD);
}
