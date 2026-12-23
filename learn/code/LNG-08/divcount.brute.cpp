// LNG-08.02 Example 1 (brute): sums floor(n / i) directly in a single loop.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    long long pairs = 0;
    for (int i = 1; i <= n; i++) pairs += n / i;
    cout << pairs << "\n";
}
