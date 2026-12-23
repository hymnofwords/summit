// Switching lamps in pairs, teaching version.
// Input: n and a string of n characters, '1' = lit and '0' = dark. One move toggles two NEIGHBOURING lamps. Output YES if
// all the lamps can be made dark, and NO if they cannot.
#include <iostream>
#include <string>
using namespace std;
// [region solve]
bool canSwitchOff(const string& lamps) {
    int lit = 0;
    for (char c : lamps) lit += (c == '1');
    if (lamps.size() == 1) return lit == 0;                  // a single lamp has no neighbour to toggle with
    // Every move changes the number of lit lamps by -2, 0 or +2, so its parity never changes.
    // The target (no lamp lit) has an even count, so an odd count is hopeless; an even count can always be cleared
    // by pushing lit lamps together, two at a time.
    return lit % 2 == 0;
}
// [endregion]

int main() {
    int n;
    string s;
    cin >> n >> s;
    cout << (canSwitchOff(s) ? "YES" : "NO") << "\n";
}
