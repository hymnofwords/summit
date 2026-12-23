// LNG-06.01 The product first, then its sign. Wrong when a * b does not fit. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    long long a, b;
    cin >> a >> b;
    long long p = a * b;
    if (p > 0) {
        cout << "positive\n";
    } else if (p < 0) {
        cout << "negative\n";
    } else {
        cout << "zero\n";
    }
    // [endregion]
}
