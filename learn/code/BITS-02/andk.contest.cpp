// Biggest AND of k numbers, contest version: throw away the numbers that cannot help any more.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    long long answer = 0;
    for (int b = 59; b >= 0; --b) {
        long long bit = 1LL << b;
        int count = 0;
        for (long long x : a) count += (x & bit) != 0;             // every kept number already contains "answer"
        if (count >= k) {
            answer |= bit;
            a.erase(remove_if(a.begin(), a.end(), [&](long long x) { return !(x & bit); }), a.end());   // keep only the numbers with the bit
        }
    }
    // [endregion]
    printf("%lld\n", answer);
}
