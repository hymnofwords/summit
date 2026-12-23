#include <bits/stdc++.h>
using namespace std;

int main() {
    long long nmax, vmax;
    scanf("%lld %lld", &nmax, &vmax);
    vector<long long> t;
    long long x;
    while (scanf("%lld", &x) == 1) t.push_back(x);
    if (t.empty() || t[0] < 1 || t[0] > nmax) { puts("BAD N"); return 0; }
    long long n = t[0];
    if ((long long)t.size() - 1 < n) { puts("TOO FEW"); return 0; }
    for (long long i = 1; i <= n; ++i) {
        if (t[i] < -vmax || t[i] > vmax) { printf("OUT OF RANGE %lld\n", i); return 0; }
    }
    puts((long long)t.size() - 1 > n ? "TOO MANY" : "OK");
}
