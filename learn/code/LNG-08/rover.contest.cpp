// LNG-08.03 Example 2 (contest): compact loop with explicit bounce clamp.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region rover]
    int L, pos, maxFuel, m;
    cin >> L >> pos >> maxFuel >> m;
    int dir = 1, fuel = maxFuel;
    for (int i = 0; i < m; i++) {
        char cmd; cin >> cmd;
        if (cmd == 'M' && fuel > 0) {
            if (pos + dir < 0 || pos + dir > L) dir = -dir;
            pos += dir;
            fuel--;
        } else if (cmd == 'T') {
            dir = -dir;
        } else if (cmd == 'C') {
            fuel = min(maxFuel, fuel + 2);
        }
    }
    cout << pos << " " << (dir == 1 ? 'R' : 'L') << " " << fuel << "\n";
    // [endregion]
}
