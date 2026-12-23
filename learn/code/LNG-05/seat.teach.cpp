// LNG-05.02 Example 1: row and place of seat s, with k seats in a row.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region seat]
    long long s, k;
    cin >> s >> k;
    long long before = s - 1;          // seats in front of this one
    cout << before / k + 1 << " " << before % k + 1 << "\n";
    // [endregion]
}
