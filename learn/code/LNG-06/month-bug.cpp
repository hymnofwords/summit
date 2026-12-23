// LNG-06.03 Story: the breaks are missing, so every month falls through to default. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int m, y;
    cin >> m >> y;
    int days;
    switch (m) {
        case 4: case 6: case 9: case 11:
            days = 30;
        case 2:
            days = 28;
        default:
            days = 31;
    }
    cout << days << "\n";
    // [endregion]
    (void)y;
}
