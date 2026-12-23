// LNG-04.05 Example 2: the side of the largest square floor you can lay with x tiles.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tiles]
    int t;
    cin >> t;
    while (t--) {
        long long x;
        cin >> x;
        long long side = sqrt(x);                    // a very good guess
        while (side * side > x) side--;              // repair it with whole numbers
        while ((side + 1) * (side + 1) <= x) side++;
        cout << side << "\n";
    }
    // [endregion]
}
