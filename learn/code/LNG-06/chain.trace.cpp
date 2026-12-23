// LNG-06.01 Trace: which questions the else-if chain asks for each weight, and where it stops.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| Weight | `w <= 2000`? | `w <= 10000`? | `w <= 30000`? | Price |\n|---:|---|---|---|---|\n";
    for (int w : {1500, 2000, 2001, 9000, 30000, 45000}) {
        int limits[] = {2000, 10000, 30000};
        string prices[] = {"4.50", "7.90", "15.00"};
        string cell[3] = {"not asked", "not asked", "not asked"}, price = "REFUSED";
        for (int i = 0; i < 3; i++) {
            bool yes = w <= limits[i];
            cell[i] = yes ? "**yes**" : "no";
            if (yes) { price = prices[i]; break; }
        }
        cout << "| " << w << " | " << cell[0] << " | " << cell[1] << " | " << cell[2] << " | " << price << " |\n";
    }
}
