#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "     n        steps     n x ln(n)    steps / (n x ln n)\n";
    for (long long n : {1000LL, 10000LL, 100000LL, 1000000LL}) {
        long long steps = 0;
        for (long long i = 1; i <= n; ++i) for (long long j = i; j <= n; j += i) ++steps;
        double nln = n * log((double)n);
        cout << setw(8) << n << setw(13) << steps << setw(14) << fixed << setprecision(0) << nln << setw(14) << setprecision(3) << steps / nln << "\n";
    }
}
