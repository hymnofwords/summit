// Prime counting, contest version: odd numbers only, one bit each.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);
    vector<pair<int, int>> asks(q);
    int top = 2;
    for (auto& [l, r] : asks) { scanf("%d %d", &l, &r); top = max(top, r); }
    // [region snippet]
    // bit i stands for the odd number 2*i+1; a set bit means "crossed out".
    int half = (top - 1) / 2 + 1;
    vector<bool> composite(half + 1, false);
    for (long long i = 1; (2 * i + 1) * (2 * i + 1) <= top; ++i)
        if (!composite[i])
            for (long long m = (2 * i + 1) * (2 * i + 1); m <= top; m += 2 * (2 * i + 1)) composite[(m - 1) / 2] = true;
    vector<int> pre(half + 2, 0);                       // pre[i+1] = odd primes among 2*0+1 .. 2*i+1
    for (int i = 0; i <= half; ++i) pre[i + 1] = pre[i] + (i >= 1 && !composite[i]);
    auto upTo = [&](int x) {
        if (x < 2) return 0;
        return 1 + pre[(x - 1) / 2 + 1];                // the prime 2, plus the odd primes up to x
    };
    // [endregion]
    for (auto [l, r] : asks) printf("%d\n", upTo(r) - upTo(l - 1));
}
