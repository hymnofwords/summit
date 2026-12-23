// LNG-05.07 Example 2: is the year a leap year?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region leap]
    long long year;
    cin >> year;
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    cout << (leap ? 366 : 365) << "\n";
    // [endregion]
}
