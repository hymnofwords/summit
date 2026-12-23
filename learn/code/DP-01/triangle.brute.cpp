#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<long long>> t;
long long go(int r, int c) {
    if (r == n - 1) return t[r][c];
    return t[r][c] + max(go(r + 1, c), go(r + 1, c + 1));
}
int main() {
    scanf("%d", &n);
    t.resize(n);
    for (int r = 0; r < n; ++r) { t[r].resize(r + 1); for (auto& x : t[r]) scanf("%lld", &x); }
    printf("%lld\n", go(0, 0));
}
