// LNG-05.06 Example 2 with a loop, for any number of others.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rank]
    long long mine, other;
    cin >> mine;
    int place = 1;
    while (cin >> other) place += other < mine;
    cout << place << "\n";
    // [endregion]
}
