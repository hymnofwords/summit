// LNG-05.01 Operations that have a name and no sign.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region named]
    int a = 4, b = 11;
    cout << min(a, b) << " " << max(a, b) << " " << abs(a - b) << "\n";
    cout << max({a, b, 7}) << "\n";
    // [endregion]
}
