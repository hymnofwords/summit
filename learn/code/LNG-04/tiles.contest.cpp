// LNG-04.05 Example 2 with long double, which holds every long long exactly.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tiles]
    int t;
    cin >> t;
    for (long long x; t-- && cin >> x;) cout << (long long)sqrtl(x) << "\n";
    // [endregion]
}
