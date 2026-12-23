// LNG-03.07 Which settings stay on.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region sticky]
    cout << 2.0 / 3 << "\n";
    cout << fixed << setprecision(3) << 2.0 / 3 << "\n";
    cout << 2.0 / 3 << " " << 7.0 << " " << 42 << "\n";      // still fixed, 3 digits; 42 is an int
    cout << defaultfloat << setprecision(6) << 2.0 / 3 << "\n";
    cout << setw(5) << 42 << "|" << 42 << "|\n";             // setw lasts for one item only
    cout << setfill('0') << setw(5) << 42 << "|" << setw(5) << 7 << "|\n";
    cout << hex << 255 << " " << 16 << dec << " " << 255 << "\n";
    cout << boolalpha << (3 > 2) << noboolalpha << " " << (3 > 2) << "\n";
    // [endregion]
}
