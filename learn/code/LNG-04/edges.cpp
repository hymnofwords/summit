// LNG-04.05: the ends of the range of a double, and what lies behind them.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region edges]
    double big = numeric_limits<double>::max();
    double small = numeric_limits<double>::min();
    double zero = 0;
    cout << big << " " << small << "\n";
    cout << big * 10 << " " << -1 / zero << " " << isnan(zero / zero) << " " << isnan(sqrt(-1.0)) << "\n";
    // [endregion]
}
