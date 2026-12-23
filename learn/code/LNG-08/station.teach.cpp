// LNG-08.04 Example 2 (teaching): space-station tick where order of sub-rules matters!
// Each tick: (1) apply incoming hit to shield first, overflow to hull;
//            (2) if hull <= 0, destroyed (stop!);
//            (3) otherwise recharge shield by regen, capped at maxShield.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region station]
    long long hull, shield, maxShield, regen;
    int ticks;
    cin >> hull >> shield >> maxShield >> regen >> ticks;
    int survived = 0;
    for (int t = 1; t <= ticks; t++) {
        long long hit;
        cin >> hit;
        long long absorbed = min(shield, hit);   // 1. shield absorbs first
        shield -= absorbed;
        hull -= (hit - absorbed);                // leftover hits hull
        if (hull <= 0) {                         // 2. check destruction BEFORE regen
            hull = 0;
            break;
        }
        shield = min(maxShield, shield + regen); // 3. surviving ship recharges
        survived = t;
    }
    cout << survived << " " << hull << " " << shield << "\n";
    // [endregion]
}
