// LNG-05.07 Example 2, one number decides: full centuries need 400, all others 4.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region leap]
    long long year;
    cin >> year;
    cout << 365 + (year % (year % 100 == 0 ? 400 : 4) == 0) << "\n";
    // [endregion]
}
