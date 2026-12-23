// LNG-02.03 A one-test solution wrapped in a loop inside main: its "return 0" now ends every test.
// [region return]
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        bool negative = false;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            if (x < 0) negative = true;
        }
        if (negative) {
            cout << "YES\n";
            return 0;       // was fine with one test case; now it ends the whole program
        }
        cout << "NO\n";
    }
}
// [endregion]
