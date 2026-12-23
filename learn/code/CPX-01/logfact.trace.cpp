#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| n | (n/2) x log2(n/2) | log2(n!) | n x log2(n) |\n|---:|---:|---:|---:|\n";
    for (int n : {4, 16, 64, 256, 1024, 4096, 65536}) {
        double lo = n / 2.0 * log2(n / 2.0), mid = lgamma(n + 1.0) / log(2.0), hi = n * log2((double)n);
        cout << "| " << n << " | " << fixed << setprecision(0) << lo << " | " << mid << " | " << hi << " |\n";
    }
}
