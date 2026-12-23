// LNG-05.04 Example 1, full buses plus one if somebody is left.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region buses]
    long long n, seats;
    cin >> n >> seats;
    long long buses = n / seats + (n % seats != 0);
    cout << buses << " " << buses * seats - n << "\n";
    // [endregion]
}
