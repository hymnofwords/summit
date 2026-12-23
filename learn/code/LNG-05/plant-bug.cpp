// LNG-05.05 Example 2 with *= and a whole division on the right.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    long long height, percent, weeks;
    cin >> height >> percent >> weeks;
    while (weeks-- > 0) height *= (100 + percent) / 100;
    cout << height << "\n";
    // [endregion]
}
