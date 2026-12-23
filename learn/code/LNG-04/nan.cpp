// LNG-04.06: a value that is not equal to itself, and two zeros.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region nan]
    double odd = sqrt(-1.0);
    cout << (odd == odd) << " " << isnan(odd) << "\n";
    cout << (0.0 == -0.0) << " " << -0.0 << "\n";
    // [endregion]
}
