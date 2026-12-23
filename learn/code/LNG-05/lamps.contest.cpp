// LNG-05.04 Example 3, from the first multiple to the last one.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region lamps]
    long long l, r, k;
    cin >> l >> r >> k;
    long long first = (l + k - 1) / k;
    long long last = r / k;
    cout << last - first + 1 << "\n";
    // [endregion]
}
