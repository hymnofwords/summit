// LNG-05.01 Example 1, sum up to last minus sum up to first - 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region chapter]
    long long a, b;
    cin >> a >> b;
    cout << b - a + 1 << " " << b * (b + 1) / 2 - a * (a - 1) / 2 << "\n";
    // [endregion]
}
