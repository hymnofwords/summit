#include <bits/stdc++.h>
using namespace std;
int main() {
    int d;
    scanf("%d", &d);
    long long lo = 1, hi = 10;
    for (int i = 1; i < d; ++i) { lo *= 10; hi *= 10; }
    if (d == 1) lo = 1;
    long long count = 0;
    for (long long v = lo; v < hi; ++v) {
        string s = to_string(v);
        bool ok = true;
        for (size_t i = 1; i < s.size(); ++i) if (abs(s[i] - s[i - 1]) > 1) ok = false;
        count += ok;
    }
    printf("%lld\n", count % 1000000007);
}
