#include <bits/stdc++.h>
using namespace std;
// Keeps the plates in a plain vector and searches it every time.
int main() {
    int capacity, events;
    cin >> capacity >> events;
    vector<long long> lot;
    for (int i = 0; i < events; ++i) {
        char kind;
        long long id;
        cin >> kind >> id;
        int at = -1;
        for (int j = 0; j < (int)lot.size(); ++j) if (lot[j] == id) at = j;
        if (kind == 'A') {
            if (at != -1) cout << "ALREADY\n";
            else if ((int)lot.size() >= capacity) cout << "FULL\n";
            else { lot.push_back(id); cout << "OK\n"; }
        } else {
            if (at == -1) cout << "UNKNOWN\n";
            else { lot.erase(lot.begin() + at); cout << "BYE\n"; }
        }
    }
    cout << lot.size() << "\n";
}
