#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    // [region snippet]
    vector<int> v = a;
    sort(v.begin(), v.end());
    map<int, int> rk;                           // first time a value appears in sorted order gets the next rank
    for (int x : v) if (!rk.count(x)) { int r = rk.size(); rk[x] = r; }
    for (int i = 0; i < n; ++i) printf("%d%c", rk[a[i]], i + 1 == n ? '\n' : ' ');
    int q;
    scanf("%d", &q);
    while (q--) {
        int x;
        scanf("%d", &x);
        printf("%d\n", (int)(lower_bound(v.begin(), v.end(), x) - v.begin()));
    }
    // [endregion]
}
