// LNG-08.02 Trace: exact step counts comparing n^2, n(n-1)/2, harmonic sum, and n^3.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| `n` | `sum floor(n/i)` (harmonic) | `n(n-1)/2` (triangle) | `n^2` (square) | `n^3` (cube) |\n";
    cout << "|---:|---:|---:|---:|---:|\n";
    for (long long n : {8LL, 50LL, 100LL, 500LL, 5000LL, 100000LL}) {
        long long h = 0;
        for (long long i = 1; i <= n; i++) h += n / i;
        long long tri = n * (n - 1) / 2;
        long long sq = n * n;
        string cube = (n <= 5000) ? to_string(n * n * n) : "10^15";
        cout << "| " << n << " | " << h << " | " << tri << " | " << sq << " | " << cube << " |\n";
    }
}
