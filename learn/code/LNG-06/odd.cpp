// LNG-06.01 Odd or even for every sign: compare the remainder with 0, or use the number as the condition.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region odd]
    for (int n : {7, -7, 0, -4}) {
        if (n % 2 != 0) {              // the same as: if (n % 2)
            cout << n << " odd\n";
        } else {
            cout << n << " even\n";
        }
    }
    // [endregion]
}
