// LNG-03.02 Example 1: n departure times on one line, with a space between them.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region row]
    int n, first, gap;
    cin >> n >> first >> gap;

    for (int i = 0; i < n; i++) {        // runs n times: i is 0, 1, ..., n - 1
        if (i > 0) cout << ' ';          // a space before every number except the first
        cout << first + i * gap;
    }
    cout << '\n';                        // one line end, after the whole row
    // [endregion]
}
