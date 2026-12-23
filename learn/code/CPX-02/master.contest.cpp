#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b, n; int d;
    cin >> a >> b >> d >> n;
    // [region snippet]
    long long total = 0, calls = 1;                // calls on this level of the tree
    while (true) {
        total += calls * (d == 0 ? 1 : d == 1 ? n : n * n);
        if (n < b) break;
        n /= b, calls *= a;
    }
    // [endregion]
    cout << total << "\n";
}
