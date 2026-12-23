// LNG-05.03 Example 1 without the brackets.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    long long a, b;
    cin >> a >> b;
    cout << a * b / a + b << "\n";
    // [endregion]
}
