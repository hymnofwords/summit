#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<ll> key(n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        key[i] = (ll)x - (i + 1);
    }
    sort(key.begin(), key.end());              // equal keys now sit side by side: no hash table at all
    ll pairs = 0;
    for (int i = 0, j; i < n; i = j) {
        for (j = i; j < n && key[j] == key[i]; ++j) {}
        ll run = j - i;
        pairs += run * (run - 1) / 2;
    }
    // [endregion]
    printf("%lld\n", pairs);
}
