#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    vector<long long> s = a;
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    int m = s.size();
    vector<int> bit(m + 1, 0);
    long long inv = 0;
    for (int i = n - 1; i >= 0; --i) {                     // count smaller values already seen to the right
        int p = lower_bound(s.begin(), s.end(), a[i]) - s.begin();
        for (int x = p; x > 0; x -= x & -x) inv += bit[x];
        for (int x = p + 1; x <= m; x += x & -x) ++bit[x];
    }
    printf("%lld\n", inv);
}
