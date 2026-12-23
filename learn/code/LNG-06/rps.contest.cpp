// LNG-06.05 Example 2, contest version: number the signs so that each one beats the one before it.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region rps]
    char a, b;
    cin >> a >> b;
    int x = (a == 'P') + 2 * (a == 'S');   // R = 0, P = 1, S = 2
    int y = (b == 'P') + 2 * (b == 'S');
    int d = (x - y + 3) % 3;               // 0 draw, 1 first wins, 2 second wins
    if (d == 0) cout << "draw\n";
    else if (d == 1) cout << "first\n";
    else cout << "second\n";
    // [endregion]
}
