#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    int r, b;
    cin >> r >> b;
    // [region snippet]
    static long long C[61][61];
    for (int n = 0; n <= r + b; ++n)
        for (int k = 0; k <= n; ++k) C[n][k] = k == 0 || k == n ? 1 : C[n - 1][k - 1] + C[n - 1][k];
    long long good = 0;
    for (int first = 0; first <= b; first += 2) good += C[r + b - first - 1][r - 1];
    // [endregion]
    cout << fraction(good, C[r + b][r]) << "\n";
}
