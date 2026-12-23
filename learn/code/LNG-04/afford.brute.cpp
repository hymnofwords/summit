// Check with 128-bit products.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) { long long n, p, k; cin >> n >> p >> k; cout << ((__int128)n * p <= k ? "YES" : "NO") << "\n"; }
}
