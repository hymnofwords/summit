#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    cin >> n;
    // [region snippet]
    long long flips = 0;
    for (long long m = n; m > 0; m /= 2) flips += m;   // bit j flips floor(n / 2^j) times
    // [endregion]
    cout << flips << " " << __builtin_popcountll(n) << "\n";
}
