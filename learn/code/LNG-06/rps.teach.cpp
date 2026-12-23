// LNG-06.05 Example 2: rock, paper, scissors. Nine pairs, three answers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rps]
    char a, b;
    cin >> a >> b;                     // R, P or S for each player
    if (a == b) {
        cout << "draw\n";              // 3 of the 9 pairs
    } else if ((a == 'R' && b == 'S') || (a == 'S' && b == 'P') || (a == 'P' && b == 'R')) {
        cout << "first\n";             // the 3 pairs the first player wins
    } else {
        cout << "second\n";            // the 3 pairs that are left
    }
    // [endregion]
}
