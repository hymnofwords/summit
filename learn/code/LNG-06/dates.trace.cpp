// LNG-06.02 Trace: for each pair of dates, which question decides.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| First date | Second date | Years differ? | Months differ? | Days differ? | Answer |\n|---|---|---|---|---|---|\n";
    int t[][6] = {{31, 12, 2024, 1, 1, 2025}, {1, 3, 2025, 28, 2, 2025}, {9, 5, 2025, 21, 5, 2025}, {7, 7, 2025, 7, 7, 2025}};
    for (auto& r : t) {
        string c[3] = {"not asked", "not asked", "not asked"}, ans = "same";
        int a[3] = {r[2], r[1], r[0]}, b[3] = {r[5], r[4], r[3]};
        for (int i = 0; i < 3; i++) {
            if (a[i] != b[i]) { c[i] = "**yes**"; ans = a[i] < b[i] ? "earlier" : "later"; break; }
            c[i] = "no";
        }
        cout << "| " << r[0] << "." << r[1] << "." << r[2] << " | " << r[3] << "." << r[4] << "." << r[5] << " | " << c[0] << " | " << c[1] << " | " << c[2] << " | " << ans << " |\n";
    }
}
