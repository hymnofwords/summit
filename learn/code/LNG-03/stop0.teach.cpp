// LNG-03.03 Example 2: pairs until the line "0 0", with numbered answers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region stop0]
    int home, away;
    int match = 0;
    while (true) {                           // go round until a break
        cin >> home >> away;
        if (home == 0 && away == 0) break;   // both zero: this is the stop line, not a match
        match++;
        cout << "Match " << match << ": " << home + away << "\n";
    }
    // [endregion]
}
