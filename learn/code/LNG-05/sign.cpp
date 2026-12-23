// LNG-05.06 The sign of a number from two comparisons.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region sign]
    for (int x : {-8, 0, 3}) cout << (x > 0) - (x < 0) << " ";
    cout << "\n";
    // [endregion]
}
