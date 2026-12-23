// LNG-04.03: the direct comparison, with a product that leaves the long long.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n, p, k;
        cin >> n >> p >> k;
        cout << (n * p <= k ? "YES" : "NO") << "\n";
    }
}
