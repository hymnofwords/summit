// LNG-06.04 Example 2, contest version: setw and setfill write the leading zero.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region clock]
    int h, m;
    cin >> h >> m;
    cout << (h % 12 ? h % 12 : 12) << ":" << setw(2) << setfill('0') << m << (h < 12 ? " AM" : " PM") << "\n";
    // [endregion]
}
