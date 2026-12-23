// LNG-03.01 What cout prints for different kinds of things.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region print]
    int trains = 3, late = 4;
    char gate = 'b';
    int code = 'b';                          // an int can hold a letter's number
    cout << trains << late << "\n";          // no space unless you print one
    cout << trains << " " << late << "\n";
    cout << "trains + late" << "\n";         // in quotes: the text itself
    cout << trains + late << "\n";           // no quotes: the value
    cout << gate << code << 'c' << "\n";     // a char prints as a letter, an int as a number
    cout << (trains < late) << "\n";         // true prints as 1, false as 0
    cout << 7 / 2 << " " << 7 / 2.0 << "\n";
    // [endregion]
}
