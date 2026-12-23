// LNG-03.03 Wrong on purpose: each case is "n k", but the program never reads k.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    for (int tc = 1; tc <= t; tc++) {
        int n;
        cin >> n;                    // k is "not needed", so it was left out
        cout << "case " << tc << ": n = " << n << "\n";
    }
}
