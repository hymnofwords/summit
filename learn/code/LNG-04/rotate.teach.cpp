// LNG-04.01 Example 1: three players move one seat to the left, the first one goes to the end.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rotate]
    long long a, b, c;
    cin >> a >> b >> c;
    long long first = a;    // keep the value that is about to be overwritten
    a = b;
    b = c;
    c = first;
    cout << a << " " << b << " " << c << "\n";
    // [endregion]
}
