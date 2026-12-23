// LNG-06.01 n % 2 == 1 misses negative odd numbers, whose remainder is -1. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    for (int n : {7, -7, 0, -4}) {
        if (n % 2 == 1) {
            cout << n << " odd\n";
        } else {
            cout << n << " even\n";
        }
    }
    // [endregion]
}
