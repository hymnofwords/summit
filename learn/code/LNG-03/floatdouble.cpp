// LNG-03.07 float keeps about 7 digits, double about 15, long double more.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region floatdouble]
    float f = 1.0f / 3;
    double d = 1.0 / 3;
    cout << fixed << setprecision(20);
    cout << f << "\n" << d << "\n";
    // [endregion]
}
