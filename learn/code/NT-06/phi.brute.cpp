#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        ll s = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= i; ++j) s += gcd(i, j) == 1;
        cout << s << "\n";
    }
}
