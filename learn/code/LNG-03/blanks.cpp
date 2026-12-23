// LNG-03.02 Example 2: a blank line after every block, or only between blocks.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region blanks]
    int blocks = 3;
    for (int i = 1; i <= blocks; i++) {
        if (i > 1) cout << '\n';             // blank line before every block except the first
        cout << "Coach " << i << '\n';
        cout << "Seats: " << 40 + i << '\n';
    }
    // [endregion]
}
