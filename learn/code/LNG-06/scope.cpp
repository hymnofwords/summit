// LNG-06.01 Make the variable before the if, then let each branch store a value in it.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int w = 1500;
    // [region scope]
    int cents;
    if (w <= 2000) {
        cents = 450;
    } else {
        cents = 790;
    }
    cout << cents << "\n";
    // [endregion]
    // [region init]
    if (int rest = w % 1000; rest != 0) {
        cout << rest << " grams over a full kilo\n";
    } else {
        cout << "whole kilos, rest " << rest << "\n";   // rest exists in both branches
    }
    // [endregion]
}
