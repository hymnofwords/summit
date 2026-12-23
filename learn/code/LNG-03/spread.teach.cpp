// LNG-03.06 Example 1: a million temperatures; print the warmest, the coldest and the difference.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region spread]
    ios::sync_with_stdio(false);     // line 1 of the fast I/O line
    cin.tie(nullptr);                // line 2; nothing is read or printed before these

    int n;
    cin >> n;
    int warmest = -1000000000, coldest = 1000000000;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        warmest = max(warmest, x);
        coldest = min(coldest, x);
    }
    cout << warmest << " " << coldest << " " << warmest - coldest << "\n";
    // [endregion]
}
