// LNG-06.04 Example 2: 24-hour time to 12-hour time with AM and PM.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region clock]
    int h, m;
    cin >> h >> m;
    int h12 = h % 12 == 0 ? 12 : h % 12;     // 0 and 12 are both shown as 12
    string half = h < 12 ? "AM" : "PM";
    cout << h12 << ":" << (m < 10 ? "0" : "") << m << " " << half << "\n";
    // [endregion]
}
