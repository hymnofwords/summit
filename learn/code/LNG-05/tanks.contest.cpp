// LNG-05.08 Example 2, new values calculated together.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tanks]
    long long a, b;
    int hours;
    cin >> a >> b >> hours;
    while (hours--) {
        pair<long long, long long> next = {a - a / 2 + b / 2, b - b / 2 + a / 2};
        tie(a, b) = next;
    }
    cout << a << " " << b << "\n";
    // [endregion]
}
