// LNG-06.02 Example 2: which of two dates comes first. The year decides; only on a tie the month; then the day.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region dates]
    int d1, m1, y1, d2, m2, y2;
    cin >> d1 >> m1 >> y1 >> d2 >> m2 >> y2;
    if (y1 != y2) {                    // different years: the year decides
        if (y1 < y2) {
            cout << "earlier\n";
        } else {
            cout << "later\n";
        }
    } else if (m1 != m2) {             // same year: the month decides
        if (m1 < m2) {
            cout << "earlier\n";
        } else {
            cout << "later\n";
        }
    } else if (d1 != d2) {             // same month too: the day decides
        if (d1 < d2) {
            cout << "earlier\n";
        } else {
            cout << "later\n";
        }
    } else {
        cout << "same\n";
    }
    // [endregion]
}
