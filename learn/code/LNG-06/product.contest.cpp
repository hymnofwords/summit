// LNG-06.01 Example 2, contest version: multiply the two signs, which are only -1, 0 or 1.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region product]
    long long a, b;
    cin >> a >> b;
    int s = ((a > 0) - (a < 0)) * ((b > 0) - (b < 0));
    if (s > 0) cout << "positive\n";
    else if (s < 0) cout << "negative\n";
    else cout << "zero\n";
    // [endregion]
}
