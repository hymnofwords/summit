// LNG-04.07 Example 2: the rest of a·b when it is divided by m, all up to 10^18.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region mulmod]
    int t;
    cin >> t;
    while (t--) {
        long long a, b, m;
        cin >> a >> b >> m;
        long long rest = (__int128)a * b % m;    // large in the middle, small again at the end
        cout << rest << "\n";
    }
    // [endregion]
}
