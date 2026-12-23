// LNG-05.04 Example 1: buses needed for n children, and free seats in the last one.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region buses]
    long long n, seats;
    cin >> n >> seats;
    long long buses = (n + seats - 1) / seats;
    cout << buses << " " << buses * seats - n << "\n";
    // [endregion]
}
