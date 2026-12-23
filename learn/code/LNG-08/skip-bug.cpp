// LNG-08.04: shows the difference between manual i++ inside a for-loop header vs body.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region skip]
    string s = "XXYYX";
    int pairsFor = 0, pairsWhile = 0;
    for (int i = 0; i + 1 < (int)s.size(); i++) {   // header adds 1
        if (s[i] == s[i + 1]) {
            pairsFor++;
            i++;                                    // body adds 1 MORE (total +2)
        }
    }
    int i = 0;
    while (i + 1 < (int)s.size()) {
        if (s[i] == s[i + 1]) { pairsWhile++; i += 2; }
        else i += 1;
    }
    cout << pairsFor << " " << pairsWhile << "\n";
    // [endregion]
}
