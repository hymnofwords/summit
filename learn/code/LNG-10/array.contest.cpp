#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Fixed-size global array: size = largest n + a few. Global means zero-filled
// and stored outside the small function stack. Usage: read n, then a[0..n-1].
const int MAXN = 200'005;
ll a[MAXN];
// [endregion]

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    ll sum = 0;
    for (int i = n - 1; i >= 0; i--) {
        cout << a[i] << (i ? ' ' : '\n');
        sum += a[i];
    }
    cout << sum << '\n';
}
