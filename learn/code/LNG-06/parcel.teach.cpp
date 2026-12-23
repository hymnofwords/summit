// LNG-06.01 Example 1: the price of a parcel, from the lightest class up.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region parcel]
    int w;
    cin >> w;                          // weight in grams
    if (w <= 2000) {
        cout << "4.50\n";
    } else if (w <= 10000) {           // here w is already more than 2000
        cout << "7.90\n";
    } else if (w <= 30000) {           // and here more than 10000
        cout << "15.00\n";
    } else {
        cout << "REFUSED\n";           // everything that is left: more than 30000
    }
    // [endregion]
}
