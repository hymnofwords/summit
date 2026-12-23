// LNG-08.01: break inside an inner loop leaves ONLY the inner loop.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region inner]
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            if (j == 2) break;         // stops j, not i
            cout << "(" << i << "," << j << ") ";
        }
        cout << "| ";
    }
    cout << "\n";
    // [endregion]
}
