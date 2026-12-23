// LNG-04.07 Example 2 without __int128: double and add, with no value above 2·10^18.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region mulmod]
    int t;
    long long a, b, m;
    cin >> t;
    while (t-- && cin >> a >> b >> m) {
        long long rest = 0;
        for (a %= m; b > 0; b /= 2) {
            if (b % 2 == 1) rest = (rest + a) % m;
            a = a * 2 % m;
        }
        cout << rest << "\n";
    }
    // [endregion]
}
