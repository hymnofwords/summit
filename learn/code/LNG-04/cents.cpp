// LNG-04.06: from euros to cents, and loops that count in tenths.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region cents]
    double price = 0.29;
    cout << (int)(price * 100) << " " << llround(price * 100) << "\n";

    int rounds = 0;
    for (double x = 0; x < 1.0; x += 0.1) rounds++;
    cout << rounds << "\n";

    rounds = 0;
    for (int i = 0; i < 10; i++) rounds++;      // x would be i / 10.0
    cout << rounds << "\n";
    // [endregion]
}
