// LNG-08.04 Example 2 (contest): same ordered rules with explicit if/else for hit.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region station]
    long long hull, shield, maxShield, regen;
    int ticks;
    cin >> hull >> shield >> maxShield >> regen >> ticks;
    int survived = 0;
    for (int t = 1; t <= ticks; t++) {
        long long hit; cin >> hit;
        if (hit <= shield) shield -= hit;
        else { hull -= (hit - shield); shield = 0; }
        if (hull <= 0) { hull = 0; break; }
        shield = min(maxShield, shield + regen);
        survived = t;
    }
    cout << survived << " " << hull << " " << shield << "\n";
    // [endregion]
}
