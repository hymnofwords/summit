// LNG-06.01 Example 1, contest version: the same chain, asked from the heaviest class down.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region parcel]
    int w;
    cin >> w;
    if (w > 30000) cout << "REFUSED\n";
    else if (w > 10000) cout << "15.00\n";
    else if (w > 2000) cout << "7.90\n";
    else cout << "4.50\n";
    // [endregion]
}
