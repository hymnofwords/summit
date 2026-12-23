#include <bits/stdc++.h>
using namespace std;
typedef __int128 big;
int main() {
    int q; scanf("%d", &q);
    while (q--) {
        char buf[16]; long long L;
        scanf("%15s %lld", buf, &L);
        string s = buf;
        long long ans = 0;
        if (s == "n") ans = L;
        else if (s == "nlogn") {
            long long lo = 0, hi = L;
            while (lo < hi) {
                long long mid = lo + (hi - lo + 1) / 2;
                big steps = (big)mid * (64 - __builtin_clzll(mid));
                if (steps <= L) lo = mid; else hi = mid - 1;
            }
            ans = lo;
        } else if (s == "n2") {
            ans = (long long)sqrtl((long double)L);
            while ((big)ans * ans > L) --ans;
            while ((big)(ans + 1) * (ans + 1) <= L) ++ans;
        } else if (s == "n3") {
            ans = (long long)cbrtl((long double)L);
            while ((big)ans * ans * ans > L) --ans;
            while ((big)(ans + 1) * (ans + 1) * (ans + 1) <= L) ++ans;
        } else if (s == "2^n") ans = 63 - __builtin_clzll(L);
        else {
            big f = 1;
            while (f * (ans + 1) <= L) { ++ans; f *= ans; }
        }
        printf("%lld\n", ans);
    }
}
