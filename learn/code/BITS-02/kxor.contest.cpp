// Subarrays with a given xor, contest version: sort the prefix values and pair them up by value.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, K;
    scanf("%d %d", &n, &K);
    vector<int> P(n + 1, 0);
    for (int i = 1; i <= n; ++i) { int x; scanf("%d", &x); P[i] = P[i - 1] ^ x; }
    // [region snippet]
    sort(P.begin(), P.end());
    long long answer = 0;
    for (size_t i = 0; i < P.size();) {
        size_t j = i;
        while (j < P.size() && P[j] == P[i]) ++j;
        long long c = j - i;                                         // c prefixes share the value v = P[i]
        if (K == 0) answer += c * (c - 1) / 2;                       // any two of them
        else if (P[i] < (P[i] ^ K)) {                                // count each unordered pair of values once
            auto range = equal_range(P.begin(), P.end(), P[i] ^ K);
            answer += c * (range.second - range.first);
        }
        i = j;
    }
    // [endregion]
    printf("%lld\n", answer);
}
