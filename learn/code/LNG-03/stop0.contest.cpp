// LNG-03.03 Example 2, contest version: read and test in one line.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region stop0]
    int a, b, id = 0;
    while (cin >> a >> b && (a != 0 || b != 0))
        cout << "Match " << ++id << ": " << a + b << "\n";
    // [endregion]
}
