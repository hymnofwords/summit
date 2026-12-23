// LNG-05.07 The first test protects the second one.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region guard]
    int cakes = 12;
    for (int guests : {5, 0, 20}) {
        if (guests != 0 && cakes / guests >= 2) cout << guests << ": at least two each\n";
        else cout << guests << ": no\n";
    }
    // [endregion]
}
