// Factorial remainders, contest version: answer offline in sorted order, memory O(Q) instead of O(max n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long M;
    int q;
    scanf("%lld %d", &M, &q);
    // [region snippet]
    vector<pair<int, int>> ask(q);                       // (n, original position)
    for (int i = 0; i < q; ++i) { scanf("%d", &ask[i].first); ask[i].second = i; }
    sort(ask.begin(), ask.end());
    vector<long long> out(q);
    long long f = 1 % M;
    int at = 0;                                          // f currently equals at! mod M
    for (auto [n, pos] : ask) {
        while (at < n && f != 0) f = f * ++at % M;       // once f hits 0 it stays 0 for every larger n
        if (f == 0) at = n;
        out[pos] = f;
    }
    // [endregion]
    for (long long v : out) printf("%lld\n", v);
}
