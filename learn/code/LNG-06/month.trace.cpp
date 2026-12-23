// LNG-06.03 Trace: the days in every month of 2025, with and without break.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| Month | With `break` | Without `break` | Lines that ran without `break` |\n|---:|---:|---:|---|\n";
    for (int m = 1; m <= 12; m++) {
        int good = 31;
        switch (m) { case 4: case 6: case 9: case 11: good = 30; break; case 2: good = 28; break; }
        int bad = 0; string ran;
        switch (m) {
            case 4: case 6: case 9: case 11: bad = 30; ran += "30, ";
            [[fallthrough]];
            case 2: bad = 28; ran += "28, ";
            [[fallthrough]];
            default: bad = 31; ran += "31";
        }
        cout << "| " << m << " | " << good << " | " << bad << " | " << ran << " |\n";
    }
}
