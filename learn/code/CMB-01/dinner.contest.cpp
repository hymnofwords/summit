// "The round dinner", contest version: the formula (n - 3) * (n - 2)!, halved for mirror images.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
ll roundDinner(int n, bool mirrorSame) {      // 3 <= n <= 20
    ll f = 1;
    for (int i = 2; i <= n - 2; i++) f *= i;  // (n - 2)!
    ll apart = (n - 3) * f;                   // (n - 1)! - 2 (n - 2)! = (n - 3)(n - 2)!
    return mirrorSame ? apart / 2 : apart;
}
// [endregion]

int main() {
    int t; cin >> t;
    while (t--) { int n, m; cin >> n >> m; cout << roundDinner(n, m == 1) << '\n'; }
}
