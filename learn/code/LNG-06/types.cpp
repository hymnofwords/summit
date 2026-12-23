// LNG-06.04 Both sides of ? : become one type before the choice is made.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region types]
    bool yes = true;
    cout << (yes ? 7 : 1) / 2 << "\n";        // both int
    cout << (yes ? 7 : 0.5) / 2 << "\n";      // int and double: both double
    vector<int> v = {4, 8, 15};
    cout << (yes ? -1 : v.size()) << "\n";    // int and size_t: both unsigned
    // [endregion]
}
