// LNG-06.01 Example 2: the sign of a * b without calculating a * b.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region product]
    long long a, b;
    cin >> a >> b;
    if (a == 0 || b == 0) {
        cout << "zero\n";
    } else if ((a > 0) == (b > 0)) {   // both positive or both negative
        cout << "positive\n";
    } else {
        cout << "negative\n";
    }
    // [endregion]
}
