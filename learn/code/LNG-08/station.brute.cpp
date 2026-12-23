// LNG-08.04 Example 2 (brute): drains shield and hull 1 point at a time for small inputs.
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long hull, shield, maxShield, regen; int ticks;
    cin >> hull >> shield >> maxShield >> regen >> ticks;
    int survived = 0;
    for (int t = 1; t <= ticks; t++) {
        long long hit; cin >> hit;
        for (long long k = 0; k < hit; k++) {
            if (shield > 0) shield--;
            else hull--;
        }
        if (hull <= 0) { hull = 0; break; }
        for (long long k = 0; k < regen && shield < maxShield; k++) shield++;
        survived = t;
    }
    cout << survived << " " << hull << " " << shield << "\n";
}
