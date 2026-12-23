// LNG-04.03: the smallest int has no positive partner.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region mirror]
    int x;
    cin >> x;
    cout << abs(x) << " " << abs((long long)x) << "\n";
    // [endregion]
}
