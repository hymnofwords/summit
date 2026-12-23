// LNG-04.03 With -O2 this loop never ends.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region endless]
    int rounds = 0;
    for (int i = 1; i > 0; i *= 2) rounds++;
    cout << rounds;
    // [endregion]
}
