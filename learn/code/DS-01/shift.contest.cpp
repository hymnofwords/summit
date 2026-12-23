#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> key(n);
    for (int i = 0; i < n; ++i) { ll a; scanf("%lld", &a); key[i] = a - i; }
    sort(key.begin(), key.end());
    ll pairs = 0;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && key[j] == key[i]) ++j;
        ll c = j - i;
        pairs += c * (c - 1) / 2;
        i = j;
    }
    printf("%lld\n", pairs);
}
