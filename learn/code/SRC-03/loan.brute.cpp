// Reference by a different method: the closed annuity formula d = v r / (1 - (1 + r)^-m), or v / m when r = 0.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    cout << fixed << setprecision(6);
    while (t--) {
        long double v, p; int m; cin >> v >> p >> m;
        long double r = p / 100;
        long double d = r == 0 ? v / m : v * r / (1 - powl(1 + r, -(long double)m));
        cout << (double)d << '\n';
    }
}
