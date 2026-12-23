#include <bits/stdc++.h>
using namespace std;

// A car park with room for `capacity` cars. A id: a car arrives. L id: a car leaves.
int main() {
    int capacity, events;
    cin >> capacity >> events;
    set<long long> inside;                     // the plates of the cars that are in the lot now
    for (int i = 0; i < events; ++i) {
        char kind;
        long long id;
        cin >> kind >> id;
        if (kind == 'A') {
            if (inside.count(id)) cout << "ALREADY\n";            // the same car cannot park twice
            else if ((int)inside.size() == capacity) cout << "FULL\n";   // a refused car is not remembered
            else { inside.insert(id); cout << "OK\n"; }
        } else {
            if (inside.erase(id)) cout << "BYE\n";                // erase returns how many it removed
            else cout << "UNKNOWN\n";
        }
    }
    cout << inside.size() << "\n";
}
