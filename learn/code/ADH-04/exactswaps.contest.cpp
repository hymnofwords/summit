// Exactly K neighbour swaps, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    vector<int> p(n);
    for (auto& x : p) scanf("%d", &x);
    // [region snippet]
    long long inv = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) inv += p[i] > p[j];
    bool ok = k >= inv && (k - inv) % 2 == 0 && (k == inv || n >= 2);
    // [endregion]
    puts(ok ? "YES" : "NO");
}
