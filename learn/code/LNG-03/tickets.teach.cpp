// LNG-03.01 Example 1: the price of a group's tickets, and the change.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tickets]
    int adults, children;            // two boxes for whole numbers, empty so far
    int adultPrice, childPrice;
    int paid;

    cin >> adults >> children;       // first line of the input
    cin >> adultPrice >> childPrice; // second line
    cin >> paid;                     // third line

    int total = adults * adultPrice + children * childPrice;
    int change = paid - total;

    cout << total << " " << change << "\n";
    // [endregion]
}
