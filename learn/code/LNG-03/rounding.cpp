// LNG-03.07 Printing rounds to the nearest; a tie depends on what is really stored.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rounding]
    cout << fixed << setprecision(2);
    cout << 0.126 << " " << 0.125 << " " << 0.375 << "\n";
    cout << 2.675 << " " << 1.005 << "\n";
    cout << setprecision(0) << 2.5 << " " << 3.5 << "\n";
    cout << setprecision(2) << -0.001 << "\n";
    cout << setprecision(20) << 2.675 << "\n";
    // [endregion]
}
