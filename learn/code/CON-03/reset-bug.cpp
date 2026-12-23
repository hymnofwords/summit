// A multi-test program that forgets to reset a variable. The sample alone does not show it.
#include <bits/stdc++.h>
using namespace std;

long long total = 0;                     // lives for the whole run

int main() {
    int tests;
    cin >> tests;
    while (tests--) {
        int n;
        cin >> n;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            total += x;                  // never set back to 0 between tests
        }
        cout << total << "\n";
    }
}
