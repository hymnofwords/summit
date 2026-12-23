// LNG-08.01 Bug demo: shadowing outer i with inner int i (-Wshadow catches it).
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region shadow]
    int n = 3;
    int total = 0;
    for (int i = 0; i < n; i++) {
        for (int i = 0; i < n; i++) {  // shadows outer i!
            total++;
        }
    }
    cout << total << "\n";
    // [endregion]
}
