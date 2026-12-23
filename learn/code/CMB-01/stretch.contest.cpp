// "A multiple-of-n stretch", contest version.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
// [region snippet]
    vector<int> last(n, -1);
    last[0] = 0;
    ll p = 0;
    int L = -1, R = -1;
    for (int j = 1; j <= n; j++) {
        ll x; cin >> x;
        p = ((p + x) % n + n) % n;
        if (last[p] != -1 && (L == -1 || j - last[p] < R - L + 1)) L = last[p] + 1, R = j;
        last[p] = j;
    }
// [endregion]
    cout << L << ' ' << R << '\n';
}
