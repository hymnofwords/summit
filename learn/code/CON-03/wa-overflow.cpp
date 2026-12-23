// A program that passes the sample and fails a big test: the sum of squares 1^2 + ... + n^2 in an int.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (cin >> n) {
        int total = 0;                   // too small for large n
        long long exact = 0;
        for (int i = 1; i <= n; ++i) {
            total += i * i;
            exact += 1LL * i * i;
        }
        cout << "n = " << n << ": int says " << total << ", long long says " << exact << "\n";
    }
}
