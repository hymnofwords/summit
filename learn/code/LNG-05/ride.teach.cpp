// LNG-05.06 Example 1: how many may ride (at least the limit), and how many are exactly at the limit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region ride]
    int n, limit;
    cin >> n >> limit;
    int allowed = 0, exact = 0;
    for (int i = 0; i < n; i++) {
        int height;
        cin >> height;
        allowed += height >= limit;        // adds 1 for true, 0 for false
        exact += height == limit;
    }
    cout << allowed << " " << exact << "\n";
    // [endregion]
}
