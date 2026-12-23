// LNG-05.05 Example 2: a plant grows p percent a week, rounded down to whole millimetres.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region plant]
    long long height, percent, weeks;
    cin >> height >> percent >> weeks;
    while (weeks-- > 0) height += height * percent / 100;
    cout << height << "\n";
    // [endregion]
}
