#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    // [region snippet]
    map<int, int> cnt;                          // value -> how many copies are in the window
    ll total = 0;
    for (int i = 0; i < n; ++i) {
        ++cnt[a[i]];
        if (i >= k && --cnt[a[i - k]] == 0) cnt.erase(a[i - k]);
        if (i >= k - 1) total += (ll)cnt.rbegin()->first - cnt.begin()->first;
    }
    // [endregion]
    printf("%lld\n", total);
}
