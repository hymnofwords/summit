#include <bits/stdc++.h>
using namespace std;
long long T(long long n) { if (n <= 1) return 0; return T(n / 2) + T(n - n / 2) + n; }
int main() {
    cout << "| n | T(n) by the recurrence | n x log2(n) |\n|---:|---:|---:|\n";
    for (int k = 0; k <= 10; ++k) {
        long long n = 1LL << k;
        cout << "| " << n << " | " << T(n) << " | " << n * k << " |\n";
    }
    cout << "\nThe two columns agree for every power of two. For n = 1000: T = " << T(1000) << " and n x log2(n) = " << fixed << setprecision(0) << 1000 * log2(1000.0) << ".\n";
}
