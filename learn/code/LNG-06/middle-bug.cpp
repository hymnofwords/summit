// LNG-06.07 Story: strict < misses ties. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    long long a, b, c;
    cin >> a >> b >> c;
    long long mid;
    if ((a < b && b < c) || (c < b && b < a)) {
        mid = b;
    } else if ((b < a && a < c) || (c < a && a < b)) {
        mid = a;
    } else {
        mid = c;
    }
    cout << mid << "\n";
    // [endregion]
}
