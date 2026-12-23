// LNG-04.02 Example 1 without any value above the pond: halve the pond, rounding up.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region pond]
    long long area, pond;
    cin >> area >> pond;
    int days = 0;
    for (; pond > area; pond -= pond / 2) days++;
    cout << days << "\n";
    // [endregion]
}
