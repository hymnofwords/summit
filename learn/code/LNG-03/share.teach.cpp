// LNG-03.07 Example 1: for each trip, the average speed in km/h.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region share]
    cout << fixed << setprecision(9);      // once, before the first decimal is printed
    int t;
    cin >> t;
    for (int tc = 1; tc <= t; tc++) {
        int metres, seconds;
        cin >> metres >> seconds;
        double speed = 3.6 * metres / seconds;   // 3.6 is a decimal, so nothing is cut off
        cout << speed << "\n";
    }
    // [endregion]
}
