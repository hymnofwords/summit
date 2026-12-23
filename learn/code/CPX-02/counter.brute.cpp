#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n, flips = 0;
    cin >> n;
    for (long long i = 1; i <= n; ++i) flips += __builtin_popcountll(i ^ (i - 1));
    cout << flips << " " << __builtin_popcountll(n) << "\n";
}
