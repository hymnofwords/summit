// LNG-04.01: a char is a small number that cout shows as a sign; a bool is 0 or 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region chars]
    char c = 'C';
    cout << c << " " << int(c) << " " << c + 1 << " " << char(c + 1) << "\n";
    char digit = '7';
    cout << digit + 1 << " " << digit - '0' + 1 << "\n";
    bool open = 5;
    cout << open << " " << (3 < 2) << " " << boolalpha << open << "\n";
    cout << "She said \"yes\"" << " C:\\games" << " " << '\'' << "\n";
    // [endregion]
}
