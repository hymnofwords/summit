// LNG-06.03 Example 1, contest version: start at 31 and let the switch change only the exceptions.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region month]
    int m, y;
    cin >> m >> y;
    bool leap = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    int days = 31;
    switch (m) {
        case 4: case 6: case 9: case 11: days = 30; break;
        case 2: days = 28 + leap; break;
    }
    cout << days << "\n";
    // [endregion]
}
