// fuel: road of length D, a full tank lasts R, start with a full tank at 0. n stations at given places (0 < x < D).
// Fewest refuels to reach D, or -1.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long R, D;
    scanf("%d %lld %lld", &n, &R, &D);
    vector<long long> s(n);
    for (auto& x : s) scanf("%lld", &x);
    sort(s.begin(), s.end());
    long long pos = 0;
    int count = 0;
    size_t i = 0;
    while (pos + R < D) {
        long long best = -1;
        while (i < s.size() && s[i] <= pos + R) best = s[i++];
        if (best <= pos) { puts("-1"); return 0; }
        pos = best;
        ++count;
    }
    printf("%d\n", count);
}
