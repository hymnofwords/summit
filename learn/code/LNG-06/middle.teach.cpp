// LNG-06.07 Example 1: the middle of three numbers, with <= so that equal values count as "between".
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region middle]
    long long a, b, c;
    cin >> a >> b >> c;
    long long mid;
    if ((a <= b && b <= c) || (c <= b && b <= a)) {
        mid = b;                       // b lies between the other two
    } else if ((b <= a && a <= c) || (c <= a && a <= b)) {
        mid = a;
    } else {
        mid = c;
    }
    cout << mid << "\n";
    // [endregion]
}
