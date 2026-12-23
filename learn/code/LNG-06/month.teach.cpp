// LNG-06.03 Example 1: the number of days in a month, with grouped cases.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region month]
    int m, y;
    cin >> m >> y;
    int days;
    switch (m) {
        case 4: case 6: case 9: case 11:
            days = 30;
            break;
        case 2:
            if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
                days = 29;
            } else {
                days = 28;
            }
            break;
        default:                       // 1, 3, 5, 7, 8, 10 and 12
            days = 31;
    }
    cout << days << "\n";
    // [endregion]
}
