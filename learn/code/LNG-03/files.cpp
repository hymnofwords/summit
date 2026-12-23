// LNG-03.04 Reading from and writing to named files.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region freopen]
    if (!freopen("walk.in", "r", stdin)) return 1;     // from now on, cin reads walk.in
    if (!freopen("walk.out", "w", stdout)) return 1;   // and cout writes walk.out
    long long sum = 0, x;
    while (cin >> x) sum += x;
    cout << sum << "\n";
    // [endregion]
}
