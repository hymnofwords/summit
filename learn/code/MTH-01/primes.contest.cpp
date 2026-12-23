#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long n;
        cin >> n;
        if (n < 2) { cout << "none\n"; continue; }
        long long f = n;
        if (n % 2 == 0) f = 2;
        else if (n % 3 == 0) f = 3;
        else {
            for (long long x = 5; x * x <= n; x += 6) {
                if (n % x == 0) { f = x; break; }
                if (n % (x + 2) == 0) { f = x + 2; break; }
            }
        }
        if (f == n) cout << "prime\n";
        else cout << "factor " << f << "\n";
    }
    return 0;
}
