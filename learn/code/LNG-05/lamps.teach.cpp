// LNG-05.04 Example 3: how many lamps from number l to r have a number divisible by k?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region lamps]
    long long l, r, k;
    cin >> l >> r >> k;
    cout << r / k - (l - 1) / k << "\n";
    // [endregion]
}
