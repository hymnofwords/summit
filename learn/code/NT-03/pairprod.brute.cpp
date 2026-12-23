#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    unsigned __int128 total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) total += (unsigned __int128)a[i] * a[j];   // exact: at most 45 * 10^36
    printf("%lld\n", (long long)(total % 1000000007));
}
