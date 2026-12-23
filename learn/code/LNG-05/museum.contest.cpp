// LNG-05.05 Example 1 with max.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region museum]
    int n;
    cin >> n;
    long long inside = 0, most = 0;
    while (n--) {
        long long change;
        cin >> change;
        most = max(most, inside += change);
    }
    cout << inside << " " << most << "\n";
    // [endregion]
}
