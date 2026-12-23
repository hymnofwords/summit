// LNG-04.04: the rest of a negative number is negative.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region hours]
    int now = 3, back = 5;
    cout << (now - back) % 24 << " " << ((now - back) % 24 + 24) % 24 << "\n";
    cout << -7 % 2 << " " << (-7 % 2 == 1) << " " << (-7 % 2 != 0) << "\n";
    // [endregion]
}
