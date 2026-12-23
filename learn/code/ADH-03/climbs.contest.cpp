#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    reverse(p.begin() + k, p.end());                          // start from 1..n (n-1 climbs), reverse the tail to remove the extra climbs
    for (int i = 0; i < n; ++i) printf("%d%c", p[i], i + 1 < n ? ' ' : '\n');
}
