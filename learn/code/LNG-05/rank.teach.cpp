// LNG-05.06 Example 2: your place among four runners (shorter time is better, equal times share a place).
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rank]
    long long mine, a, b, c;
    cin >> mine >> a >> b >> c;
    int place = 1 + (a < mine) + (b < mine) + (c < mine);
    cout << place << "\n";
    // [endregion]
}
