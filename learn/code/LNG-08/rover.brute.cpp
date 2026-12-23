// LNG-08.03 Example 2 (brute): explicit switch handling every corner case separately.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, pos, maxFuel, m; cin >> L >> pos >> maxFuel >> m;
    int dir = 1, fuel = maxFuel;
    for (int i = 0; i < m; i++) {
        char cmd; cin >> cmd;
        switch (cmd) {
            case 'M':
                if (fuel == 0) break;
                if (dir == 1) {
                    if (pos == L) { dir = -1; pos = L - 1; }
                    else pos++;
                } else {
                    if (pos == 0) { dir = 1; pos = 1; }
                    else pos--;
                }
                fuel--;
                break;
            case 'T': dir = (dir == 1 ? -1 : 1); break;
            case 'C': fuel = (fuel + 2 > maxFuel ? maxFuel : fuel + 2); break;
        }
    }
    cout << pos << " " << (dir == 1 ? 'R' : 'L') << " " << fuel << "\n";
}
