// LNG-04.04 Example 1: how many whole percent are done?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region progress]
    int t;
    cin >> t;
    while (t--) {
        long long done, total;
        cin >> done >> total;
        cout << done * 100 / total << "\n";   // multiply first, then cut
    }
    // [endregion]
}
